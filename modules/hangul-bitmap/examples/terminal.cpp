// SPDX-License-Identifier: MIT
#include "bp/hangul_bitmap.h"

#include <charconv>
#include <cstdio>
#include <string_view>
#include <vector>

namespace {

struct Glyph {
    std::uint8_t rows[bp::kHangulGlyphHeight];
};

bool ParseCodepoint(std::string_view input, std::uint32_t& codepoint) {
    if (input.starts_with("U+") || input.starts_with("u+")) {
        input.remove_prefix(2);
    }
    const char* end = input.data() + input.size();
    const auto result = std::from_chars(input.data(), end, codepoint, 16);
    return result.ec == std::errc{} && result.ptr == end;
}

}  // namespace

int main(int argc, char** argv) {
    if (argc == 2 && std::string_view(argv[1]) == "--help") {
        std::puts("Usage: bp_hangul_example [U+HEX ...]\n"
                  "Prints 8 x 12 bitmap glyphs for U+AC00 through U+D7A3.");
        return 0;
    }

    const char* sample[] = {"U+D55C", "U+AE00"};
    const bool useSample = argc == 1;
    const int glyphCount = useSample ? 2 : argc - 1;
    std::vector<Glyph> glyphs;
    for (int index = 0; index < glyphCount; ++index) {
        const char* input = useSample ? sample[index] : argv[index + 1];
        std::uint32_t codepoint = 0;
        Glyph glyph{};
        if (!ParseCodepoint(input, codepoint) || !bp::ComposeHangulGlyph(codepoint, glyph.rows)) {
            std::fprintf(stderr, "Invalid modern Hangul syllable: %s\n", input);
            return 1;
        }
        glyphs.push_back(glyph);
    }

    for (int row = 0; row < bp::kHangulGlyphHeight; ++row) {
        for (std::size_t index = 0; index < glyphs.size(); ++index) {
            if (index > 0) {
                std::putchar(' ');
            }
            for (int column = 0; column < bp::kHangulGlyphWidth; ++column) {
                const auto mask = 1u << (bp::kHangulGlyphWidth - 1 - column);
                std::putchar((glyphs[index].rows[row] & mask) != 0 ? '#' : '.');
            }
        }
        std::putchar('\n');
    }
}
