# Huayin character model drafts

The owner requested that these two work-in-progress figures be kept in [draft PR #147](https://github.com/Maeximilion/roads-of-jade/pull/147) for possible reuse. The [Huayin concept references](huayin-character-references.md) remain the visual target. The faces, clothing, materials and silhouettes still require design review.

| File | Contents |
| --- | --- |
| [Huayin-Anatomie.blend](../../art-source/characters/huayin/drafts/Huayin-Anatomie.blend) | Editable Blender 4.3 scene with both figures, separate eyes and hair, an embedded eye texture, and body shape keys. |
| [Huayin-Frau-Anatomie.glb](../../art-source/characters/huayin/drafts/Huayin-Frau-Anatomie.glb) | Female body and eyes, UVs and vertex colors, and eight morph targets for stature, body fullness, glutes and bust. |
| [Huayin-Mann-Anatomie.glb](../../art-source/characters/huayin/drafts/Huayin-Mann-Anatomie.glb) | Male body and eyes, UVs and vertex colors, and eight morph targets for stature, body fullness, glutes and muscularity. |

These files contain unrigged anatomy drafts. The hair study and procedural skin material are in the Blender source. The GLBs contain the body geometry, eyes and exported skin colors. Clothing, skinning, animation, and Unreal import remain open.

## Source and permitted use

- **Body topology, morph data, eye geometry and eye texture** came from the bundled MakeHuman assets at revision `a8bc2d54ff0ac92e78ff71431b1023eda42bf482`. The inputs are `makehuman/data/3dobjs/base.obj`, target data under `makehuman/data/targets/`, and eye assets under `makehuman/data/eyes/`. The upstream license identifies these assets as CC0 1.0. [MakeHuman asset license and explanation](https://github.com/makehumancommunity/makehuman/blob/a8bc2d54ff0ac92e78ff71431b1023eda42bf482/LICENSE.md)
- **Huayin adaptations** were made for Roads of Jade. The draft uses body proportions adjusted for these characters, frontal facial landmarks and colors taken from the generated concept, and original hair geometry and Blender materials.
- **Distribution** is authorized for this public draft PR. Production use and integration are separate project decisions.
