# Huayin residential studies

These four editable studies support the street art review in [issue #106](https://github.com/Maeximilion/roads-of-jade/issues/106). The archive contains only house-local geometry and shading. Street placement, collision, engine materials and performance captures are outside its scope.

| Blender source | Placed parts | Assembled triangles | Study |
| --- | ---: | ---: | --- |
| `art-source/environment/huayin/drafts/Huayin-House-78.blend` | 88 | 86,710 | First residential assembly with hinged shutters and a closed double door |
| `art-source/environment/huayin/drafts/Huayin-House-79.blend` | 88 | 86,710 | Revised porch and entrance step |
| `art-source/environment/huayin/drafts/Huayin-House-01.blend` | 86 | 85,894 | Narrower assembly for geometric fit checks |
| `art-source/environment/huayin/drafts/Huayin-House-02.blend` | 88 | 86,710 | Alternate assembly for geometric fit checks |

## Source and permitted use

Roads of Jade created the meshes procedurally from original dimensions and profiles for the project. The kit includes a masonry base, timber frame, plaster panels, lattice windows, shutters, doors, roof tiles and porch fittings. The scenes use original vertex colors and local shader nodes. They contain no third-party models, texture files or linked libraries. Credit Roads of Jade. The intended use is public source review for this project. Inclusion in a game build or a later release remains undecided.

## Opening and checking the studies

Open each file in Blender 5.2.5. Collection 01 shows the house. Each placement shares mesh data with one of 27 reusable masters in hidden collection 00. Editing a master changes every placement of that part in the file. The assembled counts above exclude the hidden masters.

The unit is one meter. Blender negative Y faces the entrance side. For local Unreal coordinates in centimeters use X = −100 × Blender Y, Y = −100 × Blender X and Z = 100 × Blender Z. The door and shutter leaves rotate around their local Z axes. The corner color attribute is `Farbe`. The `Kachel_1m` UV layer uses a one-meter repeat with intentional overlap.

All four scenes were reopened and compared with the source assemblies for vertex positions, triangle order, UVs, colors, transforms, linked meshes and hinge placement. These studies await visual acceptance. They do not establish gameplay readiness or approve a production run.
