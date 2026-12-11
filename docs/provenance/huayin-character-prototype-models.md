# Huayin character model drafts

This archive keeps the original unrigged studies for [Adam and Eve](../design/character-body-types.md). The [Huayin concepts](huayin-character-references.md) set the visual target. Neither draft has passed character art review.

| Source | Contents |
| --- | --- |
| `art-source/characters/huayin/drafts/Huayin-Anatomie.blend` | Blender 5.2 scene with both bodies, separate eyes and hair, a packed eye texture, procedural skin materials and shape keys. |
| `art-source/characters/huayin/drafts/Huayin-Frau-Anatomie.glb` | Eve's body and eyes, UVs, skin vertex colors and eight morph targets. |
| `art-source/characters/huayin/drafts/Huayin-Mann-Anatomie.glb` | Adam's body and eyes, UVs, skin vertex colors and eight morph targets. |

Both GLBs carry the same target names on the body and the eyes within each figure. Six names are shared across the pair: `Size_Shorter`, `Size_Taller`, `Body_Slimmer`, `Body_Fuller`, `Glutes_Smaller` and `Glutes_Larger`. Eve also has `Bust_Smaller` and `Bust_Larger`. Adam also has `Muscles_Less` and `Muscles_More`. The hair studies remain in the Blender scene. Clothing, skinning, animation and engine integration remain open.

## Source and permitted use

The MakeHuman Team released the bundled graphical assets under [CC0 1.0](https://github.com/makehumancommunity/makehuman/blob/a8bc2d54ff0ac92e78ff71431b1023eda42bf482/LICENSE.md). These studies use revision `a8bc2d54ff0ac92e78ff71431b1023eda42bf482` of the MakeHuman distribution. Inputs include `makehuman/data/3dobjs/base.obj`, morph data under `makehuman/data/targets/`, eye geometry under `makehuman/data/eyes/high-poly/` and `makehuman/data/eyes/materials/brown_eye.png`.

Roads of Jade adjusted the proportions, fitted facial landmarks and colors to the front concept, and created the hair geometry and Blender materials. The public archive is for design review under the [source register](../../governance/source-policy.json). Art acceptance and release distribution remain separate decisions.
