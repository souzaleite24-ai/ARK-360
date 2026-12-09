# ARK-360 T-Rex: rig and runtime integration

## Blender asset layout

The Blender generator creates independent mesh objects for the torso, chest, belly, hips, neck, skull, snout, lower jaw, three tail sections, both forearms/claws, both thighs/shins/feet/toe claws, eyes/brows and teeth. Each mesh object is assigned to an armature bone through a vertex group and Armature modifier.

Required actions:
- `TREX_WALK`
- `TREX_RUN`
- `TREX_ROAR`
- `TREX_ATTACK`

The Blender CI step validates that the required bones, mesh modifiers and actions exist before exporting the editable BLEND and FBX.

## Xbox 360 runtime status

The current XSDK renderer in `src/main.c` draws the island and its dinosaur as one static scene index buffer. It does not yet load FBX, parse skeletal animation, or evaluate armature actions. Therefore the Blender FBX is an interchange asset, not a runtime-ready Xbox 360 asset.

## Required conversion/integration work

1. Convert each named Blender mesh to the ARK-360 vertex layout (position, color, UV) and 16-bit triangle indices.
2. Bake each action into a compact per-frame transform track for the named bones; keep the tracks in a console-friendly binary format.
3. Add independent GPU buffers for the T-Rex parts, instead of including the dinosaur in the static island buffer.
4. Evaluate the bone hierarchy on CPU each frame (or build per-part matrices), then draw each part with its own world transform.
5. Drive WALK/RUN from creature movement, ROAR from an event/timer, and ATTACK from combat state.
6. Validate frame pacing, memory use, collision bounds and animation playback on a physical RGH/JTAG Xbox 360.

Do not mark the dinosaur as animated or console-tested until steps 1-6 have been completed and tested.
