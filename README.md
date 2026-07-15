# Realtime Water

Interactive water on a checkerboard table, rendered with native OpenGL 4.5.
The surface rests still until you touch it: press and drag the left mouse
button to dip the surface and send out waves. They propagate, reflect off the
table edges, interfere and slowly fade.

Everything runs in compute and fragment shaders. There is no CPU side physics
and no external asset. The table, the water shading and the waves are all
procedural.

## How it works

The frame is a small pipeline.

1. Wave step (compute). The classic 2D wave equation with damping on a 512
   grid. The state is a ping pong pair of RG32F textures holding the current
   and previous height, which is all the leapfrog integration needs. Clamped
   sampling at the borders acts as a reflective wall. Mouse input splats a
   Gaussian dip into the current height, and displacing the surface without
   touching the previous height is what gives a drop its outward ring.

2. Table pass. A checkerboard quad on the ground plane is rendered with a
   perspective camera into the HDR target, then snapshotted so the water can
   refract it.

3. Water mesh pass. A grid mesh spanning the table is displaced by the wave
   height in the vertex shader. The fragment shader builds normals from the
   height gradient, refracts the table snapshot in screen space with depth
   absorption (crests tint the board, troughs clear it), blends a dark sky
   gradient by Fresnel and adds a GGX highlight. A very subtle ambient ripple
   keeps the highlight alive on still water.

4. Bloom and composite. A mild bloom on the brightest highlights, ACES
   tonemap, gamma.

## Build

This is a self contained Visual Studio 2022 solution. There are no external
dependencies, no package manager and nothing to download. The window and the
GL 4.5 core context are created with Win32 and WGL, and the modern GL entry
points are resolved by a small loader in `external`.

1. Open `RealtimeWater.sln` in Visual Studio 2022.
2. Pick the `Release` or `Debug` configuration, platform `x64`.
3. Build and run with F5.

Requirements: the v143 toolset (Visual Studio 2022) and the Windows 10 SDK,
both part of the Desktop development with C++ workload. A GPU and driver that
expose OpenGL 4.5 are needed at runtime.

The app links only `opengl32.lib`, `gdi32.lib` and `user32.lib`. The build uses
the Console subsystem on purpose, so shader compile logs and the loader report
show up in a console window next to the render window.

Shaders are loaded at runtime from the `shaders` folder. Running from Visual
Studio works because the debugger working directory is the project folder. A
post build step also copies `shaders` next to the executable so the built
binary runs standalone from its output directory.

## Controls

- Left mouse press: dip the surface, making a ring.
- Left mouse drag: pull a wake across the water. Speed matters.
- Escape: quit.

## Tuning

- Wave speed and decay: kWaveCoeff and kDamping in
  `src/sim/WaveSimulation.hpp`. The stability limit for the coefficient is
  0.5. Higher damping values (closer to 1) keep waves alive longer.
- Touch strength and radius: the addDrop calls in `src/Application.cpp`.
- Water depth look: the absorption vector and thickness mapping in
  `shaders/render/water_mesh.frag`.
- Ambient micro ripple: rippleStrength in the same file, zero for glass.
- Wave relief height: kHeightScale in `src/Application.hpp`, rest level
  kBaseHeight next to it.
- Camera: the constants at the top of `src/Application.cpp`.
- Grid resolution: kGridSize in `src/Application.hpp`.

## Notes and possible next steps

- The camera is fixed. Orbit controls would be a small addition in
  Application.cpp, the matrices are already there.
- Mouse input is unprojected onto the water rest plane, so the waves start
  exactly under the cursor.
- The GGX highlight can alias on busy wave fields. A filtered normal
  distribution such as Toksvig or LEAN mapping would keep it clean in motion.
- Reflection is a cheap gradient. Screen space reflections or an environment
  probe would deepen the surface.

## Layout

```
src/gl        OpenGL object wrappers (shader, compute, texture, framebuffer)
src/math      Vec3 and Mat4 camera math
src/sim       WaveSimulation, the wave equation solver
src/render    TableRenderer, WaterMesh and BloomPass
src/platform  Win32Window, the window and WGL context
external      the minimal GL 4.5 loader that replaces glad
shaders/compute  the wave and splat passes
shaders/render   the table, water and post chain
```
