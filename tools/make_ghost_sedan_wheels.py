#!/usr/bin/env python3
"""Export the original ghost sedan with four independently transformable wheels."""
import os
import sys
import math
import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import glb_inspect as g
import make_ghost_sedan as ghost


def build(out):
    mats = ghost.MATS
    material_index = ghost.MI
    body_names = [m[0] for m in mats if m[0] not in ("Tire", "Hub")]

    body = {name: ([], [], []) for name in body_names}
    wheels = []

    def add(parts, mat, geo, origin=(0.0, 0.0, 0.0)):
        vertices, normals, faces = geo
        p = parts[mat]
        offset = len(p[0])
        origin = np.asarray(origin, dtype=float)
        p[0].extend([np.asarray(v, dtype=float) - origin for v in vertices])
        p[1].extend(normals if normals is not None else [None] * len(vertices))
        p[2].extend([[i + offset for i in face] for face in faces])

    # Original wheel geometry, now grouped around each wheel's axle centre.
    for sx, side in ((1, "L"), (-1, "R")):
        for z, axle in ((1.40, "F"), (-1.40, "R")):
            cx, cy = sx * 0.80, 0.34
            parts = {"Tire": ([], [], []), "Hub": ([], [], [])}

            add(parts, "Tire",
                ghost.cyl_x(cx, cy, z, 0.34, 0.12),
                (cx, cy, z))
            add(parts, "Hub",
                ghost.cyl_x(sx * 0.932, cy, z, 0.13, 0.012, n=6),
                (cx, cy, z))

            wheels.append((f"Wheel_{axle}{side}", (cx, cy, z), parts))

    # Rebuild every non-wheel component using the original geometry calls.
    for sx in (-1, 1):
        add(body, "Seat", ghost.box((sx * 0.38, 0.45, 0.20), (0.46, 0.12, 0.50)))
        add(body, "Seat", ghost.box((sx * 0.38, 0.78, -0.08), (0.46, 0.56, 0.12)))
        add(body, "Lamp_Red", ghost.box((sx * 0.68, 0.80, -2.32), (0.32, 0.09, 0.05)))
        add(body, "Lamp_Light", ghost.box((sx * 0.68, 0.76, 2.30), (0.30, 0.08, 0.05)))
        add(body, "Mirror", ghost.box((sx * 0.99, 1.04, 0.62), (0.10, 0.08, 0.16)))

    add(body, "Seat", ghost.box((0, 0.45, -0.85), (1.25, 0.12, 0.50)))
    add(body, "Seat", ghost.box((0, 0.78, -1.12), (1.25, 0.56, 0.12)))
    add(body, "Dash", ghost.box((0, 0.80, 0.85), (1.55, 0.20, 0.40)))
    add(body, "Dash", ghost.box((0, 0.42, 0.30), (0.22, 0.20, 0.90)))
    add(body, "SteeringWheel", ghost.torus((0.37, 0.86, 0.58), 0.17, 0.016, 0.52))
    add(body, "SteeringWheel", ghost.box((0.37, 0.78, 0.72), (0.05, 0.05, 0.30)))
    add(body, "Shell", ghost.shell())

    js = {
        "asset": {"version": "2.0", "generator": "make_ghost_sedan_wheels.py"},
        "scene": 0,
        "scenes": [{"nodes": [0]}],
        "nodes": [{
            "name": "GhostSedan",
            "mesh": 0,
            "children": [1, 2, 3, 4]
        }],
        "meshes": [],
        "materials": [],
        "buffers": [{"byteLength": 0}],
        "bufferViews": [],
        "accessors": []
    }

    for name, col, emi, blend in mats:
        material = {
            "name": name,
            "doubleSided": True,
            "pbrMetallicRoughness": {
                "baseColorFactor": col,
                "metallicFactor": 0.0,
                "roughnessFactor": 0.9
            }
        }
        if emi:
            material["emissiveFactor"] = emi
        if blend:
            material["alphaMode"] = "BLEND"
        js["materials"].append(material)

    binary = bytearray()

    def put(arr, component_type, typ, target, minmax=False):
        while len(binary) % 4:
            binary.append(0)
        arr = np.ascontiguousarray(arr)
        offset = len(binary)
        binary.extend(arr.tobytes())
        js["bufferViews"].append({
            "buffer": 0,
            "byteOffset": offset,
            "byteLength": arr.nbytes,
            "target": target
        })
        accessor = {
            "bufferView": len(js["bufferViews"]) - 1,
            "componentType": component_type,
            "count": int(arr.shape[0]) if typ != "SCALAR" else int(arr.size),
            "type": typ
        }
        if minmax:
            accessor["min"] = arr.min(0).tolist()
            accessor["max"] = arr.max(0).tolist()
        js["accessors"].append(accessor)
        return len(js["accessors"]) - 1

    def make_mesh(name, parts):
        primitives = []
        for mat_name, *_ in mats:
            if mat_name not in parts:
                continue
            vertices, vertex_normals, faces = parts[mat_name]
            if not faces:
                continue
            vertices = np.asarray(vertices, np.float32)
            faces = np.asarray(faces, np.uint32)
            if any(n is None for n in vertex_normals):
                vertex_normals = ghost.normals(vertices, faces).astype(np.float32)
            else:
                vertex_normals = np.asarray(vertex_normals, np.float32)

            position_accessor = put(vertices, 5126, "VEC3", 34962, True)
            normal_accessor = put(vertex_normals, 5126, "VEC3", 34962)
            index_accessor = put(faces.reshape(-1), 5125, "SCALAR", 34963)

            primitives.append({
                "attributes": {
                    "POSITION": position_accessor,
                    "NORMAL": normal_accessor
                },
                "indices": index_accessor,
                "material": material_index[mat_name],
                "mode": 4
            })
        js["meshes"].append({"name": name, "primitives": primitives})
        return len(js["meshes"]) - 1

    make_mesh("GhostSedan_Body", body)

    for node_index, (name, position, parts) in enumerate(wheels, start=1):
        mesh_index = make_mesh(name, parts)
        js["nodes"].append({
            "name": name,
            "mesh": mesh_index,
            "translation": list(position)
        })

    g.write_glb(out, js, binary)
    print(f"Wrote {out}")
    print("Wheel nodes:", ", ".join(w[0] for w in wheels))


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit("Usage: make_ghost_sedan_wheels.py OUTPUT.glb")
    build(sys.argv[1])
