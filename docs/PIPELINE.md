# From a scene to a pixel

[Watch the short](https://trixxlab-the-last-light.trixx811.chatgpt.site/) · [Production journal](MAKING_OF.md) · [Build the engine](../README.md#render-a-frame) · [Write a scene](SCENES.md)

## Two views of one frame

| Shape and pose | Light and materials |
| --- | --- |
| ![A gray study shows Ivo tilting his head towards Lume beside the round window.](art/clay.jpg) | ![Ivo’s amber eyes meet the turquoise glow of Lume in the warm workshop.](art/light.jpg) |

*Shot 15, work frame 1,520. Both images use the same camera and 127,298 triangles, rendered again at 960 × 540 for these notes.*

Cover the right image. Follow the line across Ivo’s eyes, then look at the angle of Lume’s wings. The tilt should read even in gray. In color, the warm stove light brings the red wool forward and the cool window separates Lume from the shelves.

The production team used OpenAI Codex to write a C++17 renderer and to turn shot directions into geometry, animation curves and camera moves. The public engine contains the rendering code and a small brass orrery you can change. The production scenes, character rigs, contact tests, edit and audio are separate. The examples below use the public engine.

## How a gesture follows a finger

The shot of Lume touching Ivo’s hand needed to work twice. In the first scene he moves. In the second, she does nearly all the moving. Animating two independent paths made it easy for the tip of her filament to slide off his finger.

1. Pose the body and place the wrist. Solve for the elbow using the shoulder, wrist and a direction that tells the elbow which way to bend.
2. Follow the wrist rotation and the two rotating finger joints. The production function `lastDigit` returns the position **and orientation** of the last segment.
3. Draw a short curve around the finger in its local coordinates. Its radius is 25 mm. Blend from the free end of Lume’s filament into this curve as she catches hold.
4. Evaluate both poses at the same time. Now a small rotation of Ivo’s wrist carries the end of the filament with it.

The [orrery example](../examples/orrery.cpp) uses the same idea for a moon. A transform called `axle` places the orbital ring. The expression `axle * T(radius, 0, 0)` puts the moon on its rim. Its surface, point light and halo move together.

## Checking a reach

An elbow can point the right way while the wrist target is too far away. For a reference arm length of 0.503 m, we recorded the peak shoulder-to-wrist distance as a percentage of that length. The review threshold was 110%. We also inspected the image from the camera, since a plausible length alone says nothing about an arm crossing a scarf.

| Production shot | Action | First pass | Revised pass |
| --- | --- | ---: | ---: |
| 09 | Reaching in the snow | 127.7% | 98.0% |
| 18 | Closing the shutter | 180.1% | 95.9% |
| 19 | Opening it again | 173.4% | 92.4% |
| 42 | Sharing the scarf | 133.5% | 103.0% |

In shot 18, the target pulled the wrist about 91 cm from the shoulder. Moving Ivo’s feet and bringing the handle inside reduced that to about 48 cm. [Compare the two shutter poses](MAKING_OF.md#which-side-of-the-window). The embrace still reached 109.7%, close to our review threshold.

For each sampled frame, the production checker grouped triangles by body part. It discarded pairs with disjoint bounding boxes, then tested edges against triangles in the other group. The checks included the forearms against the head and scarf, the wings against the casing, and both hands against one another.

Across **4,056 work frames in 35 shot IDs**, 227 frames initially registered at least one intersection. The revised pass registered zero for the pairs tested. Some frames show only part of Ivo. The scan cannot rule out contacts between samples, every fold of cloth, or intersections involving untested props and background creatures. These counts describe the production review. The engine’s [automated tests](../tests/test.py) cover the standalone renderer.

## Following a frame through the engine

| Stage | What to look for in the source |
| --- | --- |
| Clock | [orrery.cpp](../examples/orrery.cpp) divides the frame index by 24. [clearSet](../include/render.h) resets the scene, triangle list, lights and halos. You can jump straight to any pose. |
| Geometry | [geometry.h](../include/geometry.h) tessellates shapes. Notice how the orrery stacks tapered cylinders and thin rings to catch narrow bands of light. |
| Visibility | [raster](../include/render.h) projects triangles, resolves depth and prepares shadows. The visible triangle supplies a material. |
| Lighting | [illuminate](../include/render.h) uses the surface finish, normal, view direction and lights. The optional [Embree 4 queries](../include/optics.h) sample reflections and transmission for selected materials, including PEARL and SILK. |
| Lens | [render](../include/render.h) calls scatter, particles, lens blur, diffusion and the final display transform. The clay branch keeps some emissions and particles, which explains the warm specks on the gray image. |
| Output | The resulting RGB triplets are in `dataOut`. Python managed the film’s frame ranges and FFmpeg encoded the RGB24 streams. |

### Try the same comparison locally

From the repository root, render one second into the example’s eight-second orbit.

```sh
make
CLAY=1 ./build/orrery 960 24 > build/shape.ppm
./build/orrery 960 24 > build/light.ppm
```

Open the two PPMs side by side. For a second experiment, remove just the `light(pivot.p, ...)` call near the end of [orrery.cpp](../examples/orrery.cpp), rebuild and render again. Look at the brass under the central sphere. The core still glows, but its neighbors lose the orange light. The engine treats emission, a halo and illumination as three separate choices.

## The clock in the edit

The scene clock identifies a pose. The edit clock tells us where the viewer sees it. Shots 41, 42 and 43 were inserted into the existing order, so the numbers no longer count upwards. The three-minute cut has **43 edit blocks**, including the epilogue. Some blocks hold several angles.

| Cut | Frames at 24 fps | Duration |
| --- | ---: | --- |
| Long edit | 5,096 | 3 min 32 s and 8 frames |
| Festival edit | 4,320 | 3 min exactly |

The shorter edit trims shot boundaries. Lume’s fall retains 288 frames across four camera angles. The final visit retains 264 frames. The letter and title occupy the last 444 frames, drawn separately with Pillow. The [journal](MAKING_OF.md#giving-lume-a-chance-to-escape) gives the fall’s timing in the short edit.

Blender 4.3.2 held the 48 segments and three audio tracks of the long edit. We also exported the embrace as a seven-second Blender study, with 168 baked shape keys per character. That let us inspect the silhouettes from other angles. The production images above come from the C++ renderer.

## Sound and delivery

The filmmaker supplied *Astral Solitude* and *Lonely Spark*, created with Flow. The sound edit brings together synthesized robot calls and mechanical gestures, a water effect made with Sound, and small percussion and object recordings from the CC0 Versilian Community Sample Library. The three-minute stereo mix runs at 48 kHz and measured about −16.9 LUFS integrated, with a true peak of −1.8 dBTP.

The [screening page](https://trixxlab-the-last-light.trixx811.chatgpt.site/) serves a 1920 × 1080 H.264 encode in three-second segments with the original AAC audio. A lighter 720p MP4 is available in the player. The [GitHub Release](https://github.com/trixxlab/last-light-engine/releases/tag/film-v4) hosts the higher-bitrate 1080p master.

[Return to the engine](../README.md) · [Production artwork and credits](art/README.md) · [License scope](../NOTICE.md)
