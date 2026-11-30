// SPDX-License-Identifier: MIT
#include "bp/hangul_bitmap.h"

#include <algorithm>
#include <cstdio>
#include <iterator>
#include <limits>

int main() {
    static_assert(bp::kHangulGlyphWidth == 8 && bp::kHangulGlyphHeight == 12);
    std::uint8_t rows[bp::kHangulGlyphHeight];
    std::uint32_t fingerprint = 2166136261u;
    std::uint32_t count = 0;

    for (auto codepoint = bp::kFirstHangulSyllable; codepoint <= bp::kLastHangulSyllable; ++codepoint) {
        std::fill(std::begin(rows), std::end(rows), 0xFF);
        if (!bp::ComposeHangulGlyph(codepoint, rows)
            || std::all_of(std::begin(rows), std::end(rows), [](std::uint8_t row) { return row == 0; })) {
            std::fprintf(stderr, "Missing bitmap for U+%04X\n", static_cast<unsigned>(codepoint));
            return 1;
        }
        for (const auto row : rows) {
            fingerprint = (fingerprint ^ row) * 16777619u;
        }
        ++count;
    }

    constexpr std::uint32_t invalidCodepoints[] = {
        0u,
        bp::kFirstHangulSyllable - 1,
        bp::kLastHangulSyllable + 1,
        std::numeric_limits<std::uint32_t>::max(),
    };
    for (const auto codepoint : invalidCodepoints) {
        std::fill(std::begin(rows), std::end(rows), 0xFF);
        if (bp::ComposeHangulGlyph(codepoint, rows)
            || std::any_of(std::begin(rows), std::end(rows), [](std::uint8_t row) { return row != 0; })) {
            std::fprintf(stderr, "Invalid code point accepted or output retained for U+%04X\n",
                         static_cast<unsigned>(codepoint));
            return 1;
        }
    }

    if (count != 11172u || fingerprint != 0x160B0D5Bu) {
        std::fprintf(stderr, "Bitmap regression: %u syllables, fingerprint %08X\n",
                     static_cast<unsigned>(count), static_cast<unsigned>(fingerprint));
        return 1;
    }
    std::printf("%u syllables, fingerprint %08X\n",
                static_cast<unsigned>(count), static_cast<unsigned>(fingerprint));
}
