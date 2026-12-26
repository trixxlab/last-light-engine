# Writing a scene

The engine builds a list of triangles, point lights and halos in memory. A scene can be a single C++ function. Save the example below as `build/simple.cpp` after running `make`.

```cpp
#include "render.h"
#include <iostream>

int main() {
    start(640);
    clearSet(0.f);
    sc.eye = {0, 1.4f, 4};
    sc.aim = {0, .6f, 0};
    box(T(0, -.1f, 0), {6, .2f, 4}, {0xb6cceb, 0, SNOW}, .03f);
    ball(T(0, .6f, 0), {.6f, .6f, .6f}, {0x1c7978, 0, PAINT}, 48);
    light({1, 1.2f, 1}, 0xffac66, 2.f, .75f);
    render();
    std::cout << "P6\n" << W << ' ' << H << "\n255\n";
    std::cout.write(reinterpret_cast<const char *>(dataOut.data()), dataOut.size());
    shutdownRenderer();
}
```

Compile and render from the repository root.

```sh
c++ -O3 -std=c++17 -Iinclude build/simple.cpp -o build/simple
./build/simple > build/simple.ppm
```

## Coordinates and timing

- Positive Y points up. The example camera looks toward the origin from positive Z. Set `sc.fov` in degrees. Rotation functions take radians.
- Compose transforms from right to left. In `T(0, 1, 0) * Rz(.5f)`, local points rotate around Z before translation. Use positive, finite dimensions. Boxes take full sizes and spheres take radii.
- A material holds a packed RGB color, emission strength and surface finish. For example, `{0xffb440, 2.f, METAL}` is warm, emissive metal. A glow value does not create a point light. Use `light` to illuminate nearby surfaces and `halo` for a visible glow.
- Call `start(width)` once per process. For each frame call `clearSet(frameIndex / 24.f)`, place the camera and objects, then call `render()`. Consume the RGB triplets in `dataOut` before rendering again. The first pixel is at the top left.
- Each frame is independent. Use elapsed time in your own function to drive motion. End the process with `shutdownRenderer()` to release the optional ray tracing resources.

## Limits

The headers define shared mutable state. Include `render.h` from one translation unit per executable. Build scenes serially within a process. For parallel batch rendering, assign disjoint frame ranges to separate processes and budget memory for each one.

This is a stylized renderer. It uses screen-space approximations for some shading, procedural surface variation and a simplified filmic display transform. The optional ray backend changes selected reflections and transmission. The engine includes no scene editor, sound system or general-purpose physics simulation.
