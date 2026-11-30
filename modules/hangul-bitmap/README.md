# Hangul Bitmap

[한국어](README.ko.md) · [MIT license](LICENSE)

Render all 11,172 modern precomposed Hangul syllables as 8×12 monochrome bitmaps. The C++20 library combines consonant and vowel strokes at runtime. It uses only the standard library and requires no font file, runtime dependency, or heap allocation when composing a glyph.

## Build and try it

Use CMake 3.25 or newer and a C++20 compiler. From the repository root, or from an extracted copy of this module with `-S .`, run the following commands.

```sh
cmake -S modules/hangul-bitmap -B build/hangul -DCMAKE_BUILD_TYPE=Release
cmake --build build/hangul --config Release
ctest --test-dir build/hangul -C Release --output-on-failure
```

Run `./build/hangul/bp_hangul_example U+D55C U+AE00` on Linux with a single-config generator or `.\build\hangul\Release\bp_hangul_example.exe U+D55C U+AE00` with Visual Studio. The example prints `한글` as ASCII pixels and accepts hexadecimal code points with an optional `U+` prefix.

## API

```cpp
#include <bp/hangul_bitmap.h>

bool HasPixelAt(std::uint32_t codepoint, int x, int y) {
    if (x < 0 || x >= bp::kHangulGlyphWidth || y < 0 || y >= bp::kHangulGlyphHeight) {
        return false;
    }
    std::uint8_t rows[bp::kHangulGlyphHeight];
    return bp::ComposeHangulGlyph(codepoint, rows)
        && (rows[y] & (1u << (bp::kHangulGlyphWidth - 1 - x))) != 0;
}
```

- Input is a Unicode code point in `U+AC00` through `U+D7A3` inclusive. Decode UTF-8 and normalize decomposed input to precomposed syllables before calling the function.
- Output contains 12 rows from top to bottom. Bit 7 is the leftmost pixel. A set bit represents foreground. The caller controls glyph spacing, clipping, scaling, and drawing.
- Invalid input returns `false` and zeros all 12 rows. Valid input returns `true` and overwrites the full buffer. Separate output buffers can be used concurrently.
- The exhaustive regression test checks every syllable and compares its combined row fingerprint with `160B0D5B`, the original game's test value.

## Use in a CMake project

Add this directory to your project with `add_subdirectory` and link the consumer with `target_link_libraries(your_target PRIVATE bp::hangul_bitmap)`. Set `BP_HANGUL_BUILD_EXAMPLE` and `BP_HANGUL_BUILD_TESTS` to enable the optional targets in a parent project.

To use an installed package, run `cmake --install build/hangul --config Release --prefix <prefix>` and configure the consumer with `-DCMAKE_PREFIX_PATH=<prefix>`. Use `find_package(BPHangulBitmap CONFIG REQUIRED)` and link the same target. The installation ships the MIT notice with the library.

The license covers the contents of this module directory. The source was extracted from BORROWED PIXELS, where it generates the Korean game text. [Project provenance](https://github.com/junido7185/borrowed-pixels/blob/main/docs/PROVENANCE.md)
