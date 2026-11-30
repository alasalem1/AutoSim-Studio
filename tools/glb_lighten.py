#!/usr/bin/env python3
"""glb_lighten.py IN.glb OUT.glb : writes a NEW glb with light, untextured interior
materials and a lighter, more transparent glass. Geometry is not touched."""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import glb_inspect as g

LIGHT = {"Skin","Trim","Seat","Seat_Insert","Carpet","Headliner","Piano","Seal",
         "Under","Plastic","Frit","Wood"}
if len(sys.argv) != 3 or sys.argv[1] == sys.argv[2]:
    sys.exit(__doc__)
js, b = g.read_glb(sys.argv[1])
n = 0
for m in js["materials"]:
    name = m.get("name")
    pbr = m.setdefault("pbrMetallicRoughness", {})
    if name in LIGHT:
        pbr.pop("baseColorTexture", None)
        pbr.pop("metallicRoughnessTexture", None)
        pbr["baseColorFactor"] = [0.52, 0.60, 0.70, 1.0]
        pbr["metallicFactor"] = 0.0
        pbr["roughnessFactor"] = 0.85
        m["emissiveFactor"] = [0.0, 0.0, 0.0]
        n += 1
    elif name == "Glass":
        pbr["baseColorFactor"] = [0.70, 0.82, 0.92, 0.22]
        m["alphaMode"] = "BLEND"; m["doubleSided"] = True
        n += 1
g.write_glb(sys.argv[2], js, b)
print(f"wrote {sys.argv[2]}; changed {n} materials")
