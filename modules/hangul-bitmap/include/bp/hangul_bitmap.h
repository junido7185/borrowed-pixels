// SPDX-License-Identifier: MIT
#pragma once

#include <cstdint>

namespace bp {

inline constexpr std::int32_t kHangulGlyphWidth = 8;
inline constexpr std::int32_t kHangulGlyphHeight = 12;
inline constexpr std::uint32_t kFirstHangulSyllable = 0xAC00u;
inline constexpr std::uint32_t kLastHangulSyllable = 0xD7A3u;

// Writes top-to-bottom bitmap rows. Bit 7 is the leftmost pixel.
// Returns false and clears all rows when codepoint is outside the syllable range.
bool ComposeHangulGlyph(
    std::uint32_t codepoint,
    std::uint8_t (&rows)[kHangulGlyphHeight]) noexcept;

}  // namespace bp
