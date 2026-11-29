#!/usr/bin/env python3
"""glb_ghost.py IN.glb OUT.glb : builds the 'ghost shell' X-ray look.
 - removes dark panel seams (Gap), wheel-arch parts (Arch), the cabin bulkhead
   (Skin:2), wheel-arch liners (Carpet:4-7) and the inner door shells (Skin:0, Skin:1)
 - keeps the paint (Paint_Blue) as a very faint, pale, translucent shell
 - lightens interior materials and makes the glass more transparent
Geometry of wheels, lights, grille, plate, mirrors and seats is not touched."""
import sys, os, argparse, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import glb_inspect as g

if len(sys.argv) != 3 or sys.argv[1] == sys.argv[2]:
    sys.exit(__doc__)
tmp = tempfile.NamedTemporaryFile(suffix=".glb", delete=False).name
g.cmd_build(argparse.Namespace(
    input=sys.argv[1], output=tmp, mesh="Body",
    remove=["Gap:*", "Arch:*", "Skin:0", "Skin:1", "Skin:2",
            "Carpet:4", "Carpet:5", "Carpet:6", "Carpet:7"]))
js, b = g.read_glb(tmp)
os.unlink(tmp)
LIGHT = {"Skin", "Trim", "Seat", "Seat_Insert", "Carpet", "Headliner", "Piano",
         "Seal", "Under", "Plastic", "Frit", "Wood"}
for m in js["materials"]:
    name = m.get("name")
    pbr = m.setdefault("pbrMetallicRoughness", {})
    if name == "Paint_Blue":
        pbr.pop("baseColorTexture", None)
        pbr["baseColorFactor"] = [0.62, 0.72, 0.82, 0.22]
        pbr["metallicFactor"] = 0.0
        pbr["roughnessFactor"] = 1.0
        m["alphaMode"] = "BLEND"
    elif name in ("Alloy", "Alloy_Dark", "Cap", "Disc_Hat"):
        pbr.pop("baseColorTexture", None)
        pbr["baseColorFactor"] = [0.09, 0.11, 0.14, 1.0]
        pbr["metallicFactor"] = 0.0
        pbr["roughnessFactor"] = 0.9
    elif name in LIGHT:
        pbr.pop("baseColorTexture", None)
        pbr.pop("metallicRoughnessTexture", None)
        pbr["baseColorFactor"] = [0.52, 0.60, 0.70, 1.0]
        pbr["metallicFactor"] = 0.0
        pbr["roughnessFactor"] = 0.85
        m["emissiveFactor"] = [0.0, 0.0, 0.0]
    elif name == "Glass":
        pbr["baseColorFactor"] = [0.70, 0.82, 0.92, 0.18]
        m["alphaMode"] = "BLEND"; m["doubleSided"] = True
g.write_glb(sys.argv[2], js, b)
print("wrote", sys.argv[2])
