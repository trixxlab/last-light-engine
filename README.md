# Last Light Engine

[![Ivo and Lume wear matching pieces of the same red scarf in the keeper’s workshop.](docs/art/together.jpg)](https://trixxlab-the-last-light.trixx811.chatgpt.site/)

**[Watch The Last Light](https://trixxlab-the-last-light.trixx811.chatgpt.site/)** · [Download the 1080p film](https://github.com/trixxlab/last-light-engine/releases/download/film-v4/The_Last_Light_V4_180s.mp4) · [Making of](docs/MAKING_OF.md) · [Build the demo](#render-a-frame)

> “Grandma, I still put out two cups. One always goes cold.”

*The Last Light* is a three-minute animated short by TrixxLab Studios. A lighthouse keeper gives a stranded creature a piece of his scarf. Later, that scrap of red wool lets us pick her out of a whole sky of lights.

This repository contains the C++17 CPU renderer we extracted from the fourth cut. It builds scenes from code, rasterizes triangles, shades materials, then adds weather and lens effects. You can render the example offline with a C++ compiler. No external assets, GPU, service account or API key are needed.

## From concept art to the screen

| [Character studies](docs/art/Characters.jpg) | [Station 07](docs/art/Station.jpg) |
| --- | --- |
| [![Early design studies for the robot and his tiny guest](docs/art/Characters.jpg)](docs/art/Characters.jpg) | [![Exterior and interior concepts for the lighthouse station](docs/art/Station.jpg)](docs/art/Station.jpg) |

The [illustrated production journal](docs/MAKING_OF.md) follows the first 30-panel storyboard through four cuts. See how a piece of red wool solved a continuity problem, why the fall through the ice needed twelve seconds, and how we caught an arm reaching 180% of its reference length.

For the engineering details, open [From a scene to a pixel](docs/PIPELINE.md). It connects the film’s lighting and animation to the C++ functions you can run here.

## A scene you can build

![A brass orrery with turquoise moons on snow under a banded planet. A still rendered with the included example.](docs/orrery.jpg)

The brass orrery is a self-contained example. Its rings rotate around a luminous core. The camera, orbiting moons, shadows and snow all follow the frame clock. Change the light in [orrery.cpp](examples/orrery.cpp) or [write a scene from scratch](docs/SCENES.md).

## Render a frame

On Linux, use a C++17 compiler and GNU Make. The example was tested with GCC on Linux.

```sh
git clone https://github.com/trixxlab/last-light-engine.git
cd last-light-engine
make demo
```

Open `build/demo.ppm` in an image viewer, or convert it with the optional FFmpeg command below.

```sh
ffmpeg -i build/demo.ppm build/demo.png
```

For a quick study of the geometry, try `CLAY=1 ./build/orrery 640 48 > build/clay.ppm`. Set the environment variable only for the process that needs it.

## Render an animation

The example accepts a width in pixels and a starting frame. With two arguments it writes one binary PPM file to standard output. Add a frame count for a raw RGB24 stream, including when the count is one. Frame zero starts at time zero. The example runs at 24 frames per second.

```sh
./build/orrery 640 0 192 | ffmpeg -v error -f rawvideo -pixel_format rgb24 \
  -video_size 640x360 -framerate 24 -i - -an -c:v libx264 -crf 18 \
  -pix_fmt yuv420p -movflags +faststart build/orrery.mp4
```

This produces an eight-second silent animation. The video command needs an FFmpeg build with libx264. To render a different time range, change the starting frame and count. Height is the integer part of width × 9/16. Use multiples of 32 for widths when encoding 4:2:0 video.

## Inside the renderer

| Source | Responsibility |
| --- | --- |
| [api.h](include/api.h) | Vectors, transforms, material types and drawing commands |
| [geometry.h](include/geometry.h) | Procedural shapes, surfaces, triangle assembly and noise |
| [render.h](include/render.h) | Rasterization, shadow maps, shading, atmosphere, depth of field, bloom and tone mapping |
| [optics.h](include/optics.h) | Optional Embree 4 queries for transmission and reflection |
| [orrery.cpp](examples/orrery.cpp) | A complete animated scene, frame clock and command-line interface |

See [Writing a scene](docs/SCENES.md) for a minimal example and the limits of this implementation. The release isolates the renderer, removes shot-specific overlays and timing, and adds a standalone example, input validation and tests. The production models, animation, soundtrack and edit remain separate. The renderer alone cannot reconstruct the film.

## Optional Embree 4 backend

With Embree 4 headers and libraries installed, run `make embree`. The resulting `build/orrery-embree` uses ray queries to sample the scene behind translucent surfaces. The default executable samples the procedural sky instead. Images from the two builds can differ.

For nonstandard installations, pass the include directory and library flags to Make.

```sh
make embree CPPFLAGS="-I/opt/embree/include" EMBREE_LIBS="-L/opt/embree/lib -lembree4"
```

## Verification

Run `make test` with Python 3 to check the default executable. After building the optional backend, run `python3 tests/test.py ./build/orrery-embree`. The tests cover the CLI, a small frame, sequence output, reproducibility within a build and the clay pass. Floating-point differences across platforms and compiler settings can affect pixel values.

## Credits and rights

TrixxLab Studios developed the film and renderer with assistance from OpenAI Codex. [Watch the three-minute film](https://trixxlab-the-last-light.trixx811.chatgpt.site/).

The film, storyboard and [production artwork](docs/art/README.md) retain their separate rights. See [film credits and rights](https://github.com/trixxlab/last-light-engine/releases/tag/film-v4).

The [MIT license](LICENSE) permits commercial use, modification and redistribution of the published software with the required notice. Read [NOTICE](NOTICE.md) for the scope of the release and [third-party credits](THIRD_PARTY.md) for upstream terms. See [SECURITY.md](SECURITY.md) for reporting and [CONTRIBUTING.md](CONTRIBUTING.md) for patches.
