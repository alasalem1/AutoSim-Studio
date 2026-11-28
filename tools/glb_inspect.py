#!/usr/bin/env python3
"""
glb_inspect.py - inspect and (non-destructively) edit a binary glTF (.glb).

Commands
--------
  report      <in.glb> [--zmin Z] [--top N]
  diagnostic  <in.glb> <out.glb> [--mesh Body] [--json components.json]
  build       <in.glb> <out.glb> --remove ID [ID ...] [--mesh Body]
  verify      <in.glb>

The input file is never modified. Requires only Python 3 and numpy.
"""
import argparse, json, struct, sys
from collections import defaultdict
import numpy as np

CT = {5120: np.int8, 5121: np.uint8, 5122: np.int16, 5123: np.uint16,
      5125: np.uint32, 5126: np.float32}
NCOMP = {"SCALAR": 1, "VEC2": 2, "VEC3": 3, "VEC4": 4,
         "MAT2": 4, "MAT3": 9, "MAT4": 16}


# ----------------------------------------------------------------- GLB I/O
def read_glb(path):
    data = open(path, "rb").read()
    magic, version, length = struct.unpack_from("<4sII", data, 0)
    if magic != b"glTF" or version != 2:
        sys.exit(f"{path}: not a glTF 2.0 binary")
    off, js, binchunk = 12, None, b""
    while off < len(data):
        clen, ctype = struct.unpack_from("<II", data, off)
        body = data[off + 8: off + 8 + clen]
        if ctype == 0x4E4F534A:
            js = json.loads(body.decode("utf-8"))
        elif ctype == 0x004E4942 and not binchunk:
            binchunk = bytes(body)
        off += 8 + clen
    return js, bytearray(binchunk)


def write_glb(path, js, binary):
    while len(binary) % 4:
        binary.append(0)
    js["buffers"][0]["byteLength"] = len(binary)
    jb = json.dumps(js, separators=(",", ":")).encode("utf-8")
    jb += b" " * ((4 - len(jb) % 4) % 4)
    total = 12 + 8 + len(jb) + 8 + len(binary)
    with open(path, "wb") as f:
        f.write(struct.pack("<4sII", b"glTF", 2, total))
        f.write(struct.pack("<II", len(jb), 0x4E4F534A)); f.write(jb)
        f.write(struct.pack("<II", len(binary), 0x004E4942)); f.write(binary)


def accessor(js, binary, idx):
    a = js["accessors"][idx]
    bv = js["bufferViews"][a["bufferView"]]
    dt = np.dtype(CT[a["componentType"]])
    n = NCOMP[a["type"]]
    stride = bv.get("byteStride", dt.itemsize * n)
    start = bv.get("byteOffset", 0) + a.get("byteOffset", 0)
    if stride == dt.itemsize * n:
        arr = np.frombuffer(binary, dtype=dt, count=a["count"] * n, offset=start)
    else:
        arr = np.empty((a["count"], n), dt)
        for i in range(a["count"]):
            arr[i] = np.frombuffer(binary, dtype=dt, count=n, offset=start + i * stride)
    return arr.reshape(a["count"], n) if n > 1 else arr.reshape(a["count"])


def prim_triangles(js, binary, prim):
    if prim.get("mode", 4) != 4:
        return None
    pos = accessor(js, binary, prim["attributes"]["POSITION"]).astype(np.float64)
    if "indices" in prim:
        idx = accessor(js, binary, prim["indices"]).astype(np.int64)
    else:
        idx = np.arange(len(pos), dtype=np.int64)
    return pos, idx[: len(idx) // 3 * 3].reshape(-1, 3)


def mat_name(js, prim):
    m = prim.get("material")
    if m is None:
        return "NoMaterial"
    return js["materials"][m].get("name", f"mat{m}")


# ------------------------------------------------------------- components
def components(pos, tris):
    """Connected components of triangles, welding coincident vertices."""
    if len(tris) == 0:
        return np.zeros(0, np.int64), 0
    _, weld = np.unique(np.round(pos, 5), axis=0, return_inverse=True)
    weld = weld.reshape(-1)
    t = weld[tris]
    nv = weld.max() + 1
    parent = np.arange(nv)

    def find(x):
        while parent[x] != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x
    for a, b, c in t:
        ra, rb, rc = find(a), find(b), find(c)
        if ra != rb: parent[rb] = ra
        if ra != rc: parent[find(rc)] = ra
    root = np.array([find(v) for v in t[:, 0]])
    _, lab = np.unique(root, return_inverse=True)
    return lab.reshape(-1), lab.max() + 1


def tri_stats(pos, tris):
    p0, p1, p2 = pos[tris[:, 0]], pos[tris[:, 1]], pos[tris[:, 2]]
    cr = np.cross(p1 - p0, p2 - p0)
    area = 0.5 * np.linalg.norm(cr, axis=1)
    nrm = cr / np.maximum(np.linalg.norm(cr, axis=1, keepdims=True), 1e-12)
    cen = (p0 + p1 + p2) / 3
    return area, nrm, cen


def analyse_mesh(js, binary, mesh_idx):
    """Return list of dicts, one per component, with stable IDs."""
    out = []
    mesh = js["meshes"][mesh_idx]
    for pi, prim in enumerate(mesh["primitives"]):
        r = prim_triangles(js, binary, prim)
        if r is None:
            continue
        pos, tris = r
        lab, n = components(pos, tris)
        area, nrm, cen = tri_stats(pos, tris)
        name = mat_name(js, prim)
        comps = []
        for c in range(n):
            sel = np.where(lab == c)[0]
            pts = pos[np.unique(tris[sel])]
            comps.append(dict(
                prim=pi, material=name, tri_ids=sel, n_tris=len(sel),
                bmin=pts.min(0), bmax=pts.max(0),
                area=float(area[sel].sum()),
                normal=(nrm[sel] * area[sel, None]).sum(0) / max(area[sel].sum(), 1e-12),
                centroid=cen[sel].mean(0)))
        comps.sort(key=lambda d: -d["n_tris"])
        for rank, d in enumerate(comps):
            d["id"] = f"{name}:{rank}"
        out.extend(comps)
    return out


def find_mesh(js, name):
    for i, m in enumerate(js["meshes"]):
        if m.get("name") == name:
            return i
    sys.exit(f"mesh '{name}' not found; available: "
             f"{[m.get('name') for m in js['meshes']]}")


# ---------------------------------------------------------------- commands
def cmd_report(a):
    js, binary = read_glb(a.input)
    print("== Nodes ==")
    for i, n in enumerate(js.get("nodes", [])):
        extra = {k: n[k] for k in ("translation", "rotation", "scale", "matrix") if k in n}
        print(f"  node {i:3d} {n.get('name','?'):20s} mesh={n.get('mesh')} {extra}")
    print("\n== Materials ==")
    for i, m in enumerate(js.get("materials", [])):
        pbr = m.get("pbrMetallicRoughness", {})
        print(f"  {i:3d} {m.get('name','?'):18s} alphaMode={m.get('alphaMode','OPAQUE'):6s} "
              f"baseColor={pbr.get('baseColorFactor')}")
    for mi, mesh in enumerate(js["meshes"]):
        print(f"\n== Mesh {mi} '{mesh.get('name')}' : {len(mesh['primitives'])} primitives ==")
        for pi, prim in enumerate(mesh["primitives"]):
            r = prim_triangles(js, binary, prim)
            if r is None:
                print(f"  prim {pi}: non-triangle mode, skipped"); continue
            pos, tris = r
            print(f"  prim {pi:2d} {mat_name(js, prim):18s} tris={len(tris):6d} "
                  f"bbox x[{pos[:,0].min():.3f},{pos[:,0].max():.3f}] "
                  f"y[{pos[:,1].min():.3f},{pos[:,1].max():.3f}] "
                  f"z[{pos[:,2].min():.3f},{pos[:,2].max():.3f}]")
    for mi, mesh in enumerate(js["meshes"]):
        if a.mesh and mesh.get("name") != a.mesh:
            continue
        comps = analyse_mesh(js, binary, mi)
        print(f"\n== Components of mesh '{mesh.get('name')}' "
              f"(top {a.top} per material, z >= {a.zmin}) ==")
        by = defaultdict(list)
        for c in comps:
            if c["bmax"][2] >= a.zmin:
                by[c["material"]].append(c)
        for mat, lst in by.items():
            print(f" [{mat}] {len(lst)} component(s) reaching z >= {a.zmin}")
            for c in lst[: a.top]:
                print(f"   {c['id']:22s} tris={c['n_tris']:6d} area={c['area']:.3f} "
                      f"n=({c['normal'][0]:+.2f},{c['normal'][1]:+.2f},{c['normal'][2]:+.2f}) "
                      f"x[{c['bmin'][0]:+.2f},{c['bmax'][0]:+.2f}] "
                      f"y[{c['bmin'][1]:.2f},{c['bmax'][1]:.2f}] "
                      f"z[{c['bmin'][2]:+.2f},{c['bmax'][2]:+.2f}]")


def _append_indices(js, binary, tri_array):
    data = tri_array.astype(np.uint32).reshape(-1).tobytes()
    while len(binary) % 4:
        binary.append(0)
    off = len(binary)
    binary.extend(data)
    js["bufferViews"].append({"buffer": 0, "byteOffset": off,
                              "byteLength": len(data), "target": 34963})
    js["accessors"].append({"bufferView": len(js["bufferViews"]) - 1,
                            "componentType": 5125, "count": int(tri_array.size),
                            "type": "SCALAR"})
    return len(js["accessors"]) - 1


def cmd_diagnostic(a):
    js, binary = read_glb(a.input)
    mi = find_mesh(js, a.mesh)
    comps = analyse_mesh(js, binary, mi)
    palette = [(0.9, 0.1, 0.1), (0.1, 0.7, 0.2), (0.1, 0.3, 0.95), (0.95, 0.8, 0.1),
               (0.8, 0.1, 0.8), (0.1, 0.8, 0.8), (1.0, 0.5, 0.0), (0.5, 0.3, 0.1),
               (0.6, 0.6, 0.6), (0.3, 0.9, 0.5)]
    old = js["meshes"][mi]["primitives"]
    new_prims, table = [], {}
    for k, c in enumerate(comps):
        base = old[c["prim"]]
        _, tris = prim_triangles(js, binary, base)
        col = palette[k % len(palette)]
        js["materials"].append({"name": f"DIAG_{c['id']}", "doubleSided": True,
                                "pbrMetallicRoughness": {
                                    "baseColorFactor": [*col, 1.0],
                                    "metallicFactor": 0.0, "roughnessFactor": 1.0}})
        p = {"attributes": dict(base["attributes"]), "mode": 4,
             "material": len(js["materials"]) - 1,
             "indices": _append_indices(js, binary, tris[c["tri_ids"]])}
        new_prims.append(p)
        table[c["id"]] = {"colour_rgb": col, "tris": c["n_tris"],
                          "bmin": c["bmin"].round(3).tolist(),
                          "bmax": c["bmax"].round(3).tolist(),
                          "area": round(c["area"], 4)}
    js["meshes"][mi]["primitives"] = new_prims
    write_glb(a.output, js, binary)
    if a.json:
        json.dump(table, open(a.json, "w"), indent=1)
    print(f"wrote {a.output} with {len(new_prims)} coloured primitives"
          + (f"; table in {a.json}" if a.json else ""))


def cmd_build(a):
    js, binary = read_glb(a.input)
    mi = find_mesh(js, a.mesh)
    comps = analyse_mesh(js, binary, mi)
    ids = {c["id"] for c in comps}
    whole = {r.split(":")[0] for r in a.remove if r.endswith(":*")}
    single = {r for r in a.remove if not r.endswith(":*")}
    unknown = single - ids
    if unknown:
        sys.exit(f"unknown component IDs: {sorted(unknown)} (run 'report' first)")
    drop = defaultdict(list)
    removed = 0
    for c in comps:
        if c["material"] in whole or c["id"] in single:
            drop[c["prim"]].append(c["tri_ids"]); removed += c["n_tris"]
    prims = js["meshes"][mi]["primitives"]
    for pi, lists in drop.items():
        _, tris = prim_triangles(js, binary, prims[pi])
        keep = np.ones(len(tris), bool)
        for l in lists:
            keep[l] = False
        prims[pi]["indices"] = _append_indices(js, binary, tris[keep])
    js["meshes"][mi]["primitives"] = [
        p for p in prims if js["accessors"][p["indices"]]["count"] > 0] if all(
        "indices" in p for p in prims) else prims
    write_glb(a.output, js, binary)
    print(f"wrote {a.output}; removed {removed} triangles in "
          f"{sum(len(v) for v in drop.values())} component(s)")


def cmd_verify(a):
    js, binary = read_glb(a.input)
    bad = 0
    for i, bv in enumerate(js.get("bufferViews", [])):
        if bv.get("byteOffset", 0) + bv["byteLength"] > len(binary):
            print(f"bufferView {i} overruns BIN chunk"); bad += 1
    for i, ac in enumerate(js.get("accessors", [])):
        if "bufferView" not in ac:
            continue
        bv = js["bufferViews"][ac["bufferView"]]
        need = ac.get("byteOffset", 0) + ac["count"] * NCOMP[ac["type"]] * np.dtype(CT[ac["componentType"]]).itemsize
        if not bv.get("byteStride") and need > bv["byteLength"]:
            print(f"accessor {i} overruns its bufferView"); bad += 1
    for mi, mesh in enumerate(js["meshes"]):
        for pi, p in enumerate(mesh["primitives"]):
            nv = js["accessors"][p["attributes"]["POSITION"]]["count"]
            if "indices" in p:
                idx = accessor(js, binary, p["indices"])
                if len(idx) % 3:
                    print(f"mesh {mi} prim {pi}: index count not multiple of 3"); bad += 1
                if len(idx) and idx.max() >= nv:
                    print(f"mesh {mi} prim {pi}: index {idx.max()} >= vertex count {nv}"); bad += 1
            if p.get("material", 0) >= len(js.get("materials", [None])):
                print(f"mesh {mi} prim {pi}: bad material index"); bad += 1
    print("OK: GLB structure is consistent" if not bad else f"{bad} problem(s) found")
    sys.exit(1 if bad else 0)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    r = sub.add_parser("report"); r.add_argument("input")
    r.add_argument("--zmin", type=float, default=-99.0)
    r.add_argument("--top", type=int, default=12)
    r.add_argument("--mesh", default="Body"); r.set_defaults(fn=cmd_report)
    d = sub.add_parser("diagnostic"); d.add_argument("input"); d.add_argument("output")
    d.add_argument("--mesh", default="Body"); d.add_argument("--json"); d.set_defaults(fn=cmd_diagnostic)
    b = sub.add_parser("build"); b.add_argument("input"); b.add_argument("output")
    b.add_argument("--mesh", default="Body")
    b.add_argument("--remove", nargs="+", required=True); b.set_defaults(fn=cmd_build)
    v = sub.add_parser("verify"); v.add_argument("input"); v.set_defaults(fn=cmd_verify)
    a = ap.parse_args()
    if a.input == getattr(a, "output", None):
        sys.exit("refusing to overwrite the input file")
    a.fn(a)


if __name__ == "__main__":
    main()
