# Third-party credits

## Algorithms used in the published source

- The integer mixer used for procedural noise in `include/geometry.h` follows Chris Wellons’s [lowbias32](https://github.com/skeeto/hash-prospector#readme). The upstream project uses the [Unlicense](https://github.com/skeeto/hash-prospector/blob/master/UNLICENSE). A [copy](LICENSES/Unlicense.txt) is included.
- The display curve in `include/render.h` uses the filmic fit published by Krzysztof Narkowicz in [ACES Filmic Tone Mapping Curve](https://knarkowicz.wordpress.com/2016/01/06/aces-filmic-tone-mapping-curve/), available under CC0 or MIT. This release uses the [CC0 1.0](LICENSES/CC0-1.0.txt) option for that fit. The renderer applies its own exposure and display transform.

## External tools and optional components

The repository distributes source and an example image. Users install any needed compilers, runtimes, headers and binaries separately.

| Component | Purpose | Terms |
| --- | --- | --- |
| [Embree 4](https://github.com/RenderKit/embree) | Optional acceleration of optical queries | [Apache 2.0](https://github.com/RenderKit/embree/blob/master/LICENSE.txt). Check the notices for the distribution you use. |
| [GCC and libstdc++](https://gcc.gnu.org/) | Reference compiler and standard library | [GCC licensing](https://gcc.gnu.org/onlinedocs/libstdc++/manual/license.html), including the GCC Runtime Library Exception where applicable |
| [GNU Make](https://www.gnu.org/software/make/) | Build commands | GNU GPL |
| [Python 3](https://docs.python.org/3/license.html) | Optional tests using its standard library | Python Software Foundation license and included notices |
| [FFmpeg](https://ffmpeg.org/legal.html) | Optional standalone conversion and encoding | LGPL or GPL depending on build configuration. The libx264 example requires a compatible build. |

Anyone redistributing compiled builds should review the exact dependencies, their licenses and any required notices for that distribution. No film soundtrack, fonts, third-party model files or software binaries are bundled.
