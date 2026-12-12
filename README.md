# Dx12Engine

A DirectX 12 engine and sample game with a lightweight scene editor.

## Engine editor

Build and run the `Dx12Editor` target on Windows with a DirectX 12-capable GPU.
The editor starts with a sample scene and provides a hierarchy, transform and
active-state inspector, primitive creation, object deletion, and frame timing.

Use the **Create** menu to add cubes, spheres, pyramids, or planes. Select an
object in the hierarchy to edit its position, rotation, scale, and active state.

In CLion, select `x64-debug` or `x64-release`, build with the matching
`x64-*-editor` build preset, and run `Dx12Editor Debug` or `Dx12Editor Release`.