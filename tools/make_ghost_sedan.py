#!/usr/bin/env python3
"""make_ghost_sedan.py OUT.glb
Builds a simple stylised translucent sedan (own geometry, no third-party model):
frosted shell, flat dark wheels with hex hubs, seats, dashboard, steering wheel.
Front is +Z, up is +Y, driver side is +X, wheels touch y = 0. Units: metres."""
import sys, os, math
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import glb_inspect as g


def normals(V, F):
    V = np.asarray(V, float); F = np.asarray(F, int)
    fn = np.cross(V[F[:, 1]] - V[F[:, 0]], V[F[:, 2]] - V[F[:, 0]])
    N = np.zeros_like(V)
    for k in range(3):
        np.add.at(N, F[:, k], fn)
    ln = np.linalg.norm(N, axis=1, keepdims=True)
    return N / np.maximum(ln, 1e-12)


def box(c, s):
    h = np.array(s, float) / 2
    V, N, F = [], [], []
    for axis in range(3):
        for sign in (-1, 1):
            n = np.zeros(3); n[axis] = sign
            u = np.zeros(3); u[(axis + 1) % 3] = 1
            w = np.cross(n, u)
            base = len(V)
            for a, b in ((-1, -1), (1, -1), (1, 1), (-1, 1)):
                V.append(np.array(c) + n * h + u * a * h + w * b * h)
                N.append(n)
            F += [[base, base + 1, base + 2], [base, base + 2, base + 3]]
    return V, N, F


def cyl_x(cx, cy, cz, r, half, n=40):
    V, N, F = [], [], []
    for side in (-1, 1):
        base = len(V)
        V.append([cx + side * half, cy, cz]); N.append([side, 0, 0])
        for i in range(n):
            a = 2 * math.pi * i / n
            V.append([cx + side * half, cy + r * math.cos(a), cz + r * math.sin(a)])
            N.append([side, 0, 0])
        for i in range(n):
            F.append([base, base + 1 + i, base + 1 + (i + 1) % n])
    base = len(V)
    for i in range(n):
        a = 2 * math.pi * i / n
        for side in (-1, 1):
            V.append([cx + side * half, cy + r * math.cos(a), cz + r * math.sin(a)])
            N.append([0, math.cos(a), math.sin(a)])
    for i in range(n):
        a0 = base + 2 * i; a1 = base + 2 * ((i + 1) % n)
        F += [[a0, a0 + 1, a1 + 1], [a0, a1 + 1, a1]]
    return V, N, F


def torus(center, R, r, tilt, nu=32, nv=12):
    V, N, F = [], [], []
    ct, st = math.cos(tilt), math.sin(tilt)
    rot = lambda x, y, z: [x, y * ct - z * st, y * st + z * ct]
    for i in range(nu):
        u = 2 * math.pi * i / nu
        for j in range(nv):
            v = 2 * math.pi * j / nv
            p = rot((R + r * math.cos(v)) * math.cos(u),
                    (R + r * math.cos(v)) * math.sin(u), r * math.sin(v))
            V.append(np.array(center) + p)
            N.append(rot(math.cos(v) * math.cos(u), math.cos(v) * math.sin(u), math.sin(v)))
    for i in range(nu):
        for j in range(nv):
            a = i * nv + j; b = ((i + 1) % nu) * nv + j
            c2 = ((i + 1) % nu) * nv + (j + 1) % nv; d = i * nv + (j + 1) % nv
            F += [[a, b, c2], [a, c2, d]]
    return V, N, F


def shell(S=80, M=56):
    prof = np.array([(-2.35, .55), (-2.25, .80), (-1.9, .98), (-1.4, 1.02), (-1.0, 1.30),
                     (-.7, 1.42), (.3, 1.44), (.6, 1.38), (1.05, .98), (1.7, .88),
                     (2.2, .78), (2.35, .55)])
    V = []
    for z in np.linspace(-2.35, 2.35, S):
        y1 = float(np.interp(z, prof[:, 0], prof[:, 1]))
        e = min(2.35 - abs(z), 0.35) / 0.35
        y0 = 0.30 + 0.25 * (1 - e)
        w = 0.92 * math.sqrt(max(min(2.38 - abs(z), 0.35) / 0.35, 0.02))
        ym, hh = (y0 + y1) / 2, max((y1 - y0) / 2, 1e-3)
        for j in range(M):
            t = 2 * math.pi * j / M
            c, s = math.cos(t), math.sin(t)
            cx = math.copysign(abs(c) ** (2 / 3.2), c)
            sy = math.copysign(abs(s) ** (2 / 3.2), s)
            y = ym + hh * sy
            x = w * cx
            if y > 0.92:
                x *= 1 - 0.30 * min((y - 0.92) / max(y1 - 0.92, 1e-3), 1.0)
            V.append([x, y, z])
    F = []
    for i in range(S - 1):
        for j in range(M):
            a = i * M + j; b = i * M + (j + 1) % M
            c2 = (i + 1) * M + (j + 1) % M; d = (i + 1) * M + j
            F += [[a, b, c2], [a, c2, d]]
    return V, None, F


MATS = [
    ("Shell", [0.62, 0.72, 0.82, 0.20], None, True),
    ("Tire", [0.06, 0.07, 0.09, 1], None, False),
    ("Hub", [0.45, 0.50, 0.60, 1], None, False),
    ("Seat", [0.78, 0.84, 0.90, 1], None, False),
    ("Dash", [0.55, 0.63, 0.73, 1], None, False),
    ("SteeringWheel", [0.15, 0.18, 0.22, 1], None, False),
    ("Lamp_Red", [0.8, 0.1, 0.1, 1], [0.9, 0.12, 0.12], False),
    ("Lamp_Light", [0.85, 0.90, 0.95, 1], [0.3, 0.3, 0.35], False),
    ("Mirror", [0.50, 0.55, 0.62, 1], None, False),
]
MI = {m[0]: i for i, m in enumerate(MATS)}


def build(out):
    parts = {k: ([], [], []) for k, *_ in MATS}

    def add(mat, geo):
        V, N, F = geo
        P = parts[mat]
        off = len(P[0])
        P[0].extend(V)
        P[1].extend(N if N is not None else [None] * len(V))
        P[2].extend([[a + off for a in f] for f in F])

    for sx in (-1, 1):
        for z in (-1.40, 1.40):
            add("Tire", cyl_x(sx * 0.80, 0.34, z, 0.34, 0.12))
            add("Hub", cyl_x(sx * 0.932, 0.34, z, 0.13, 0.012, n=6))
    for sx in (-1, 1):
        add("Seat", box((sx * 0.38, 0.45, 0.20), (0.46, 0.12, 0.50)))
        add("Seat", box((sx * 0.38, 0.78, -0.08), (0.46, 0.56, 0.12)))
        add("Lamp_Red", box((sx * 0.68, 0.80, -2.32), (0.32, 0.09, 0.05)))
        add("Lamp_Light", box((sx * 0.68, 0.76, 2.30), (0.30, 0.08, 0.05)))
        add("Mirror", box((sx * 0.99, 1.04, 0.62), (0.10, 0.08, 0.16)))
    add("Seat", box((0, 0.45, -0.85), (1.25, 0.12, 0.50)))
    add("Seat", box((0, 0.78, -1.12), (1.25, 0.56, 0.12)))
    add("Dash", box((0, 0.80, 0.85), (1.55, 0.20, 0.40)))
    add("Dash", box((0, 0.42, 0.30), (0.22, 0.20, 0.90)))
    add("SteeringWheel", torus((0.37, 0.86, 0.58), 0.17, 0.016, 0.52))
    add("SteeringWheel", box((0.37, 0.78, 0.72), (0.05, 0.05, 0.30)))
    add("Shell", shell())

    js = {"asset": {"version": "2.0", "generator": "make_ghost_sedan.py"},
          "scene": 0, "scenes": [{"nodes": [0]}],
          "nodes": [{"name": "GhostSedan", "mesh": 0}],
          "meshes": [{"name": "GhostSedan", "primitives": []}],
          "materials": [], "buffers": [{"byteLength": 0}],
          "bufferViews": [], "accessors": []}
    for name, col, emi, blend in MATS:
        m = {"name": name, "doubleSided": True,
             "pbrMetallicRoughness": {"baseColorFactor": col, "metallicFactor": 0.0,
                                      "roughnessFactor": 0.9}}
        if emi: m["emissiveFactor"] = emi
        if blend: m["alphaMode"] = "BLEND"
        js["materials"].append(m)
    b = bytearray()

    def put(arr, ct, typ, target, minmax=False):
        while len(b) % 4: b.append(0)
        off = len(b); b.extend(arr.tobytes())
        js["bufferViews"].append({"buffer": 0, "byteOffset": off,
                                  "byteLength": arr.nbytes, "target": target})
        a = {"bufferView": len(js["bufferViews"]) - 1, "componentType": ct,
             "count": int(arr.shape[0]) if typ != "SCALAR" else int(arr.size), "type": typ}
        if minmax:
            a["min"] = arr.min(0).tolist(); a["max"] = arr.max(0).tolist()
        js["accessors"].append(a)
        return len(js["accessors"]) - 1

    for name, *_ in MATS:
        V, N, F = parts[name]
        V = np.array(V, np.float32); F = np.array(F, np.uint32)
        if any(n is None for n in N):
            Nn = normals(V, F).astype(np.float32)
        else:
            Nn = np.array(N, np.float32)
        typ = "VEC3"; pa = put(V, 5126, typ, 34962, True)
        na = put(Nn, 5126, typ, 34962)
        typ = "SCALAR"; ia = put(F.reshape(-1), 5125, typ, 34963)
        js["meshes"][0]["primitives"].append(
            {"attributes": {"POSITION": pa, "NORMAL": na}, "indices": ia,
             "material": MI[name], "mode": 4})
    g.write_glb(out, js, b)
    print(f"wrote {out}")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    build(sys.argv[1])
