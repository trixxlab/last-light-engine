# The Last Light · Making a home for two

[Watch the short](https://trixxlab-the-last-light.trixx811.chatgpt.site/) · [Engine](../README.md) · [Rendering notes](PIPELINE.md) · [Artwork credits](art/README.md)

![Lume crosses the beam of the lighthouse beneath a giant planet.](art/beacon.jpg)

*Production journal by TrixxLab Studios. The notes below discuss the ending. Times refer to the three-minute cut. The last two digits in a three-part timecode count frames at 24 fps.*

## The first drawing had two chairs

The original brief gave a tiny maintenance robot a nightly duty. He kept a lighthouse running on a planet no one had visited in centuries. A light on the horizon could tell us that Ivo was waiting. How could we tell who he missed?

The answer was on the floor of his workshop. If Ivo looked after two chairs, we could hold the camera still and let the audience notice the empty one. We planned the same composition twice, first with a gap and then with a guest.

![Early exterior and interior design. Warm lamps connect the cabin window to the beacon. Two chairs face the viewer.](art/Station.jpg)

*Station 07, V1 concept board.* The circle of the porthole repeats in the lighthouse lens and the battery in Ivo’s chest. The exterior gets a wide arc of cold light. Inside, a circle of amber light holds just two seats.

## Designing a face with no mouth

![Front and back studies of Ivo, three eye expressions and front and side views of Lume.](art/Characters.jpg)

The two early concept boards came from image generation. They established proportions, colors and the size of one character relative to the other. We built the animated characters as three-dimensional geometry in code. The boards stayed on the reference side of the process.

The design notes put Ivo at 1.62 metres tall. Lume had to fit in his hands. Ivo could change the shape of two luminous eyes, tip his heavy head and let the antenna lag behind. Lume could answer with an uneven wingbeat or a tilt that copied his. The first direction for Ivo was simple. Let his eyes move down before his hand moves.

## Thirty drawings and a silent edit

[![The original thirty storyboard panels, with camera directions and French captions.](art/Storyboard.jpg)](art/Storyboard.jpg)

[Open the storyboard at full size](art/Storyboard.jpg) and compare panels 7 and 15. Both use the same workshop layout. The point of attention moves from the empty chair to Lume.

The first storyboard was scripted in Python as vector drawings. Inkscape rendered the panels. The silent animatic held each drawing for its planned duration. Its 3,216 frames ran for 2 minutes and 14 seconds. It let us test when a viewer would notice the chair before spending time animating fingers, cloth and wings.

## What changed across the cuts

| Cut | What the review revealed | What we carried forward |
| --- | --- | --- |
| V1 | The quiet opening made the filmmaker feel Ivo’s loneliness. | The nightly ritual and the second chair. |
| V2 | More detail and a fuller soundtrack still left the filmmaker less moved than the first cut. | A closer look at how long Ivo waits for a response, and two pieces of music supplied by the filmmaker. |
| V3 | The emotion came back. A forearm crossing the torso and unclear contact with the battery pulled attention away from the performance. | A small game between a finger and a filament, plus a list of contacts to inspect. |
| V3.1 | The accident, scarf and closing visit needed clearer staging. | A first pass at the fall and a visual way to recognize Lume among the others. |
| V4 | Three questions remained. Who was Grandma? What powers the light now? Where is Lume when we hear her? | A photograph, a second star and a continuous path through the porthole. |

## A photograph before a memory

| V3.1 · The stove and cups | V4 · Grandma and a younger Ivo |
| --- | --- |
| ![A stove and two mugs beside an empty chair.](art/stove-v31.jpg) | ![Grandma wears round glasses in a framed photo with Ivo by the stove.](art/stove-v4.jpg) |

In the earlier scene, the hologram could have been a message from anyone. Now the photograph appears at **00:07:18**, before the hologram. We see Grandma’s glasses, her bun and the red wool. When the blue projection starts, the audience has already met her.

## Giving Lume a chance to escape

In V3.1, the accident took four seconds. In V4 we gave it twelve, including a moment when it looks as though Lume might recover. Both the long cut and the three-minute cut keep all 288 frames.

| A brief recovery | A breath at the surface | The view from below |
| --- | --- | --- |
| ![Lume just above a break in the ice.](art/rift.jpg) | ![Lume fights to get clear of the water.](art/surface.jpg) | ![The opening closes above Lume.](art/underwater.jpg) |

| In the final edit | What changes |
| --- | --- |
| 00:22:03 | A gust interrupts Lume’s flight. |
| 00:24:09 | The camera widens. She gains height again, then loses it. |
| 00:26:09 | She hits the water. The splash starts at the same point on the flight path. |
| 00:26:21 | At water level, each wingbeat buys a little time. |
| 00:29:19 | We cut below the surface. The brightest part of the image is now out of reach. |
| 00:33:04 | The ice seals. A final pulse follows the crack. |

We described her course with positions and velocities at specific times. The camera and the splash used that same curve. The rings and droplets were animated procedurally. The regular edge of the opening still gives away the construction.

## A game the audience can remember

| 00:49 · The first touch | 02:01 · The second attempt |
| --- | --- |
| ![A filament curls up to Ivo’s fingertip.](art/hands.jpg) | ![Lume brings the filament back to the hand in the snow.](art/return.jpg) |

In the workshop Ivo offers his finger and Lume reaches back. Later, with the lighthouse running on his battery, the same gesture gets no response. We framed the second attempt low enough to leave Ivo’s face out. The small distance between the filament and the finger carries the scene.

The red scarf solves a practical problem. When Lume flies back with her family, she is one small green light among many. Showing Ivo tear off a strip of his own scarf gives us a way to find her again. It also lets him pass on something Grandma once gave him.

## Which side of the window?

| V3.1 · The grip disappears | V4 · The handle rides on the inside rail |
| --- | --- |
| ![Ivo’s arm is hidden behind his body at the porthole.](art/shutter-v31.jpg) | ![Ivo stands to one side with his hand by the interior handle.](art/shutter-v4.jpg) |

The original pose suggested Ivo was operating an outside shutter through the wall. We linked the handle to an interior track, moved his feet with the reach and let him stop halfway. He sees Lume asleep, hesitates and opens the way again. The [arm measurements](PIPELINE.md#checking-a-reach) show why moving his body mattered.

## Keeping the lighthouse lit

At **02:08:15**, the creatures gather their light into a turquoise star. The original amber battery is still in the socket. For a moment both sources are visible. The star takes over and the battery returns to Ivo. The beacon keeps its new color in the wide shot. A wing briefly passes in front of the socket during the exchange.

| 00:19 · A chair kept empty | 02:40 · A place offered |
| --- | --- |
| ![Ivo stands beside the empty chair.](art/empty.jpg) | ![Lume sits in the chair while her family gathers around Ivo.](art/full.jpg) |

The last visit takes eleven seconds. Ivo calls first. Lume answers from outside. Her scarf crosses the rim of the window before she reaches the chair, and three guests follow separately. The photograph remains in the room.

## A letter in six sentences

![The first lines of Ivo’s letter, with two small cups against a dark background.](art/card.jpg)

The first draft ended with a general thought about giving away light. By V4, we wanted to hear what Ivo would tell one person. We wrote three pairs of lines to Grandma. Each pair returns to an object the audience knows by then. The cups come first, then the strip of wool, then the chair.

[How the frames and soundtrack were made](PIPELINE.md) · [Film and artwork rights](../NOTICE.md)
