#include "bp_font.h"
#include "bp_strings.h"

#include <cstring>

namespace bp {
namespace {

struct LatinGlyph {
    char codepoint;
    std::uint8_t rows[kLatinGlyphHeight];
};

constexpr LatinGlyph kLatinGlyphs[kLatinGlyphCount] = {
    {' ', {0, 0, 0, 0, 0, 0, 0}},
    {'A', {14, 17, 17, 31, 17, 17, 17}}, {'B', {30, 17, 17, 30, 17, 17, 30}},
    {'C', {15, 16, 16, 16, 16, 16, 15}}, {'D', {30, 17, 17, 17, 17, 17, 30}},
    {'E', {31, 16, 16, 30, 16, 16, 31}}, {'F', {31, 16, 16, 30, 16, 16, 16}},
    {'G', {15, 16, 16, 23, 17, 17, 15}}, {'H', {17, 17, 17, 31, 17, 17, 17}},
    {'I', {31, 4, 4, 4, 4, 4, 31}}, {'J', {7, 2, 2, 2, 2, 18, 12}},
    {'K', {17, 18, 20, 24, 20, 18, 17}}, {'L', {16, 16, 16, 16, 16, 16, 31}},
    {'M', {17, 27, 21, 21, 17, 17, 17}}, {'N', {17, 25, 21, 19, 17, 17, 17}},
    {'O', {14, 17, 17, 17, 17, 17, 14}}, {'P', {30, 17, 17, 30, 16, 16, 16}},
    {'Q', {14, 17, 17, 17, 21, 18, 13}}, {'R', {30, 17, 17, 30, 20, 18, 17}},
    {'S', {15, 16, 16, 14, 1, 1, 30}}, {'T', {31, 4, 4, 4, 4, 4, 4}},
    {'U', {17, 17, 17, 17, 17, 17, 14}}, {'V', {17, 17, 17, 17, 17, 10, 4}},
    {'W', {17, 17, 17, 21, 21, 27, 17}}, {'X', {17, 17, 10, 4, 10, 17, 17}},
    {'Y', {17, 17, 10, 4, 4, 4, 4}}, {'Z', {31, 1, 2, 4, 8, 16, 31}},
    {'0', {14, 17, 19, 21, 25, 17, 14}}, {'1', {4, 12, 4, 4, 4, 4, 14}},
    {'2', {14, 17, 1, 2, 4, 8, 31}}, {'3', {30, 1, 1, 14, 1, 1, 30}},
    {'4', {2, 6, 10, 18, 31, 2, 2}}, {'5', {31, 16, 16, 30, 1, 1, 30}},
    {'6', {14, 16, 16, 30, 17, 17, 14}}, {'7', {31, 1, 2, 4, 8, 8, 8}},
    {'8', {14, 17, 17, 14, 17, 17, 14}}, {'9', {14, 17, 17, 15, 1, 1, 14}},
    {'.', {0, 0, 0, 0, 0, 6, 6}}, {',', {0, 0, 0, 0, 6, 4, 8}},
    {':', {0, 6, 6, 0, 6, 6, 0}}, {';', {0, 6, 6, 0, 6, 4, 8}},
    {'!', {4, 4, 4, 4, 4, 0, 4}}, {'?', {14, 17, 1, 2, 4, 0, 4}},
    {'-', {0, 0, 0, 31, 0, 0, 0}}, {'+', {0, 4, 4, 31, 4, 4, 0}},
    {'/', {1, 2, 2, 4, 8, 8, 16}}, {'\\', {16, 8, 8, 4, 2, 2, 1}},
    {'>', {16, 8, 4, 2, 4, 8, 16}}, {'<', {1, 2, 4, 8, 4, 2, 1}},
    {'=', {0, 0, 31, 0, 31, 0, 0}}, {'[', {14, 8, 8, 8, 8, 8, 14}},
    {']', {14, 2, 2, 2, 2, 2, 14}}, {'(', {2, 4, 8, 8, 8, 4, 2}},
    {')', {8, 4, 2, 2, 2, 4, 8}}, {'\'', {4, 4, 0, 0, 0, 0, 0}},
    {'"', {10, 10, 0, 0, 0, 0, 0}}, {'_', {0, 0, 0, 0, 0, 0, 31}},
    {'|', {4, 4, 4, 4, 4, 4, 4}}, {'%', {25, 26, 4, 8, 22, 6, 0}},
};

}  // namespace

bool LatinGlyphRows(char codepoint, std::uint8_t (&rows)[kLatinGlyphHeight]) noexcept {
    for (const LatinGlyph& glyph : kLatinGlyphs) {
        if (glyph.codepoint == codepoint) {
            std::memcpy(rows, glyph.rows, sizeof(rows));
            return true;
        }
    }
    std::memset(rows, 0, sizeof(rows));
    return false;
}

bool IsSupportedLatin(char codepoint) noexcept {
    std::uint8_t rows[kLatinGlyphHeight];
    return LatinGlyphRows(codepoint, rows);
}

std::int32_t MeasureLatin(const char* text, std::int32_t scale) noexcept {
    if (text && (static_cast<unsigned char>(*text)&0x80u)!=0)
        return MeasureUtf8(text,scale);
    if (!TextLanguageEnglish()) {
        const char* localized=LocalizedText(text);
        if (localized!=text) return MeasureUtf8(localized,scale);
    }
    if (!text || (scale != 1 && scale != 2)) {
        return -1;
    }
    std::int32_t width = 0;
    for (const char* at = text; *at; ++at) {
        if (!IsSupportedLatin(*at)) {
            return -1;
        }
        width += (*at == ' ' ? kLatinSpaceAdvance : kLatinAdvance) * scale;
    }
    return width;
}

bool DrawLatin(
    PixelBuffer buffer,
    std::int32_t x,
    std::int32_t y,
    const char* text,
    PaletteColor color,
    std::int32_t scale) noexcept {
    if (text && (static_cast<unsigned char>(*text)&0x80u)!=0)
        return DrawUtf8(buffer,x,y,text,color,scale);
    if (!TextLanguageEnglish()) {
        const char* localized=LocalizedText(text);
        if (localized!=text) return DrawUtf8(buffer,x,y,localized,color,scale);
    }
    if (!IsValidBuffer(buffer) || MeasureLatin(text, scale) < 0) {
        return false;
    }
    std::int32_t penX = x;
    for (const char* at = text; *at; ++at) {
        std::uint8_t rows[kLatinGlyphHeight];
        LatinGlyphRows(*at, rows);
        for (std::int32_t row = 0; row < kLatinGlyphHeight; ++row) {
            for (std::int32_t column = 0; column < kLatinGlyphWidth; ++column) {
                if ((rows[row] & (1u << (kLatinGlyphWidth - 1 - column))) != 0) {
                    FillRect(buffer, RectI{penX + column * scale, y + row * scale, scale, scale}, color);
                }
            }
        }
        penX += (*at == ' ' ? kLatinSpaceAdvance : kLatinAdvance) * scale;
    }
    return true;
}

bool DrawHangulSyllable(
    PixelBuffer buffer,
    std::int32_t x,
    std::int32_t y,
    std::uint32_t codepoint,
    PaletteColor color) noexcept {
    if (!IsValidBuffer(buffer)) {
        return false;
    }
    std::uint8_t rows[kHangulGlyphHeight];
    if (!ComposeHangulGlyph(codepoint, rows)) {
        return false;
    }
    for (std::int32_t row = 0; row < kHangulGlyphHeight; ++row) {
        for (std::int32_t column = 0; column < kHangulGlyphWidth; ++column) {
            if ((rows[row] & (1u << (kHangulGlyphWidth - 1 - column))) != 0) {
                PutPixel(buffer, x + column, y + row, color);
            }
        }
    }
    return true;
}

namespace {

bool DecodeUtf8(const char*& at,std::uint32_t& codepoint) noexcept {
    const std::uint8_t first=static_cast<std::uint8_t>(*at++);
    if (first<0x80u) { codepoint=first; return true; }
    std::uint8_t count=0;
    std::uint32_t value=0;
    if ((first&0xe0u)==0xc0u) { count=1; value=first&0x1fu; }
    else if ((first&0xf0u)==0xe0u) { count=2; value=first&0x0fu; }
    else return false;
    for (std::uint8_t index=0;index<count;++index) {
        const std::uint8_t next=static_cast<std::uint8_t>(*at++);
        if ((next&0xc0u)!=0x80u) return false;
        value=(value<<6u)|(next&0x3fu);
    }
    codepoint=value;
    return true;
}

}  // namespace

std::int32_t MeasureUtf8(const char* text,std::int32_t scale) noexcept {
    if (!text||(scale!=1&&scale!=2)) return -1;
    std::int32_t width=0;
    const char* at=text;
    while (*at) {
        std::uint32_t codepoint=0;
        if (!DecodeUtf8(at,codepoint)) return -1;
        if (codepoint<0x80u) {
            if (!IsSupportedLatin(static_cast<char>(codepoint))) return -1;
            width+=(codepoint==' '?kLatinSpaceAdvance:kLatinAdvance)*scale;
        } else {
            std::uint8_t rows[kHangulGlyphHeight]{};
            if (!ComposeHangulGlyph(codepoint,rows)) return -1;
            width+=kHangulAdvance*scale;
        }
    }
    return width;
}

bool DrawUtf8(PixelBuffer buffer,std::int32_t x,std::int32_t y,
    const char* text,PaletteColor color,std::int32_t scale) noexcept {
    if (!IsValidBuffer(buffer)||MeasureUtf8(text,scale)<0) return false;
    std::int32_t penX=x;
    const char* at=text;
    while (*at) {
        std::uint32_t codepoint=0;
        if (!DecodeUtf8(at,codepoint)) return false;
        if (codepoint<0x80u) {
            std::uint8_t rows[kLatinGlyphHeight]{};
            if (!LatinGlyphRows(static_cast<char>(codepoint),rows)) return false;
            for (std::int32_t row=0;row<kLatinGlyphHeight;++row)
                for (std::int32_t column=0;column<kLatinGlyphWidth;++column)
                    if ((rows[row]&(1u<<(kLatinGlyphWidth-1-column)))!=0)
                        FillRect(buffer,RectI{penX+column*scale,y+row*scale,scale,scale},color);
            penX+=(codepoint==' '?kLatinSpaceAdvance:kLatinAdvance)*scale;
        } else {
            std::uint8_t rows[kHangulGlyphHeight]{};
            if (!ComposeHangulGlyph(codepoint,rows)) return false;
            for (std::int32_t row=0;row<kHangulGlyphHeight;++row)
                for (std::int32_t column=0;column<kHangulGlyphWidth;++column)
                    if ((rows[row]&(1u<<(kHangulGlyphWidth-1-column)))!=0)
                        FillRect(buffer,RectI{penX+column*scale,y+row*scale,scale,scale},color);
            penX+=kHangulAdvance*scale;
        }
    }
    return true;
}

static_assert(sizeof(kLatinGlyphs) / sizeof(kLatinGlyphs[0]) == kLatinGlyphCount);

}  // namespace bp
