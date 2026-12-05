#pragma once

// Drawing into a plain pixel buffer: rectangles, text and a QR code. Nothing
// here touches libnx, so the same code renders the screens on a workstation
// (tools/preview.cpp) as on the console.

#include <stdint.h>

#include <string>

#include "stb_truetype.h"

namespace app {

/// One pixel as the framebuffer holds it (PIXEL_FORMAT_RGBA_8888): R, G, B, A
/// in memory order, which is 0xAABBGGRR read as a little-endian word.
using Color = uint32_t;

constexpr Color rgb(uint32_t hex) {
    return 0xFF000000u | (hex & 0xFFu) << 16 | (hex & 0xFF00u) | (hex >> 16 & 0xFFu);
}

struct Canvas {
    uint32_t* pixels;
    int width;
    int height;
    int stride;  ///< in pixels
};

struct Font {
    stbtt_fontinfo info;
    bool loaded = false;
};

/// The system's own fonts, in the order a character is looked for: the
/// shared fonts as the system orders them for the console's language (the
/// standard one, or the Chinese or Korean one first), and Nintendo's
/// extension font, which draws the controller buttons at private-use code
/// points (U+E0E0 is the A button).
struct Fonts {
    static constexpr int kMax = 8;
    Font list[kMax];
    int count = 0;
};

/// Puts a font at the end of the order; false when `data` is not one or
/// there is no room.
bool addFont(Fonts& fonts, const unsigned char* data);
/// Whether the fonts draw every character of `utf8`. Spaces, no-break spaces
/// and U+200B need no glyph of their own.
bool drawsAll(const Fonts& fonts, const std::string& utf8);

void fillRect(Canvas& canvas, int x, int y, int w, int h, Color color);
/// Blends `color` at `alpha` (0–255) over what is already there.
void blendRect(Canvas& canvas, int x, int y, int w, int h, Color color, int alpha);
void fillRoundRect(Canvas& canvas, int x, int y, int w, int h, int radius, Color color);
void fillCircle(Canvas& canvas, int cx, int cy, int radius, Color color);
/// A line `width` pixels thick through `count` points, given as x, y pairs,
/// with round ends and joints. The path may run back over itself.
void strokePath(Canvas& canvas, const float* xy, int count, float width, Color color);
/// Straight RGBA bytes, blended by their own alpha.
void blitRgba(Canvas& canvas, const uint8_t* rgba, int w, int h, int x, int y);

int textWidth(const Fonts& fonts, const std::string& utf8, float size);
/// Draws one line with its baseline at `baseline`; returns its width.
int drawText(Canvas& canvas, const Fonts& fonts, const std::string& utf8, int x, int baseline, float size,
             Color color);
/// Wraps within `maxWidth` at spaces and at U+200B, which Japanese and Chinese
/// put between phrases; returns the baseline of the last line.
int drawParagraph(Canvas& canvas, const Fonts& fonts, const std::string& utf8, int x, int baseline, int maxWidth,
                  float size, int lineHeight, Color color);
/// A QR code for `text` on a white square `size` pixels wide, quiet zone
/// included. Returns false when the text does not fit a QR code.
bool drawQr(Canvas& canvas, const std::string& text, int x, int y, int size);

}  // namespace app
