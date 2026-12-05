#include "canvas.hpp"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include <vector>

#define STB_TRUETYPE_IMPLEMENTATION
#include "stb_truetype.h"

#include "qrcodegen.h"

namespace app {

namespace {

inline uint32_t channel(Color color, int shift) { return color >> shift & 0xFFu; }

inline void blendPixel(uint32_t* pixel, Color color, int alpha) {
    if (alpha <= 0) return;
    if (alpha >= 255) {
        *pixel = color | 0xFF000000u;
        return;
    }
    uint32_t dst = *pixel;
    uint32_t out = 0xFF000000u;
    for (int shift = 0; shift < 24; shift += 8) {
        uint32_t value = (channel(color, shift) * alpha + channel(dst, shift) * (255 - alpha) + 127) / 255;
        out |= value << shift;
    }
    *pixel = out;
}

// One code point from UTF-8; malformed bytes come back as U+FFFD one at a time.
uint32_t nextCodepoint(const std::string& text, size_t& index) {
    unsigned char lead = (unsigned char)text[index++];
    if (lead < 0x80) return lead;
    int extra = lead >= 0xF0 ? 3 : lead >= 0xE0 ? 2 : lead >= 0xC0 ? 1 : -1;
    if (extra < 0 || index + extra > text.size()) return 0xFFFD;
    uint32_t value = lead & (0x3F >> extra);
    for (int i = 0; i < extra; i++) {
        unsigned char next = (unsigned char)text[index];
        if ((next & 0xC0) != 0x80) return 0xFFFD;
        value = value << 6 | (next & 0x3F);
        index++;
    }
    return value;
}

// Where a line may break in Japanese and Chinese; it is never drawn.
constexpr uint32_t kZeroWidthSpace = 0x200B;
const char* const kZeroWidthSpaceUtf8 = "\xE2\x80\x8B";

bool isNoBreakSpace(uint32_t codepoint) { return codepoint == 0xA0 || codepoint == 0x202F; }

// The first font in the order that has the glyph.
const Font* fontFor(const Fonts& fonts, uint32_t codepoint, int* glyph) {
    for (int i = 0; i < fonts.count; i++) {
        const Font* font = &fonts.list[i];
        if (!font->loaded) continue;
        *glyph = stbtt_FindGlyphIndex(&font->info, (int)codepoint);
        if (*glyph != 0) return font;
    }
    // A font without a no-break space draws it as a space.
    if (isNoBreakSpace(codepoint)) return fontFor(fonts, ' ', glyph);
    return NULL;
}

// Walks the line glyph by glyph; `canvas` is null when only measuring.
float layoutLine(Canvas* canvas, const Fonts& fonts, const std::string& text, float x, int baseline, float size,
                 Color color) {
    float pen = x;
    const Font* previousFont = NULL;
    int previousGlyph = 0;
    for (size_t index = 0; index < text.size();) {
        uint32_t codepoint = nextCodepoint(text, index);
        if (codepoint == kZeroWidthSpace) continue;
        int glyph = 0;
        const Font* font = fontFor(fonts, codepoint, &glyph);
        if (font == NULL) continue;
        float scale = stbtt_ScaleForPixelHeight(&font->info, size);
        if (font == previousFont && previousGlyph != 0) {
            pen += scale * stbtt_GetGlyphKernAdvance(&font->info, previousGlyph, glyph);
        }
        int advance = 0, bearing = 0;
        stbtt_GetGlyphHMetrics(&font->info, glyph, &advance, &bearing);
        if (canvas != NULL) {
            float shift = pen - floorf(pen);
            int x0, y0, x1, y1;
            stbtt_GetGlyphBitmapBoxSubpixel(&font->info, glyph, scale, scale, shift, 0, &x0, &y0, &x1, &y1);
            int w = x1 - x0, h = y1 - y0;
            if (w > 0 && h > 0) {
                std::vector<unsigned char> bitmap((size_t)w * h);
                stbtt_MakeGlyphBitmapSubpixel(&font->info, bitmap.data(), w, h, w, scale, scale, shift, 0, glyph);
                int left = (int)floorf(pen) + x0;
                int top = baseline + y0;
                for (int row = 0; row < h; row++) {
                    int py = top + row;
                    if (py < 0 || py >= canvas->height) continue;
                    for (int col = 0; col < w; col++) {
                        int px = left + col;
                        if (px < 0 || px >= canvas->width) continue;
                        blendPixel(&canvas->pixels[py * canvas->stride + px], color, bitmap[row * w + col]);
                    }
                }
            }
        }
        pen += scale * advance;
        previousFont = font;
        previousGlyph = glyph;
    }
    return pen - x;
}

}  // namespace

bool addFont(Fonts& fonts, const unsigned char* data) {
    if (data == NULL || fonts.count >= Fonts::kMax) return false;
    Font& font = fonts.list[fonts.count];
    font.loaded = stbtt_InitFont(&font.info, data, stbtt_GetFontOffsetForIndex(data, 0)) != 0;
    if (font.loaded) fonts.count++;
    return font.loaded;
}

bool drawsAll(const Fonts& fonts, const std::string& utf8) {
    for (size_t index = 0; index < utf8.size();) {
        const uint32_t codepoint = nextCodepoint(utf8, index);
        if (codepoint == ' ' || codepoint == kZeroWidthSpace || isNoBreakSpace(codepoint)) continue;
        int glyph = 0;
        if (fontFor(fonts, codepoint, &glyph) == NULL) return false;
    }
    return true;
}

void fillRect(Canvas& canvas, int x, int y, int w, int h, Color color) { blendRect(canvas, x, y, w, h, color, 255); }

void blendRect(Canvas& canvas, int x, int y, int w, int h, Color color, int alpha) {
    int x0 = x < 0 ? 0 : x, y0 = y < 0 ? 0 : y;
    int x1 = x + w > canvas.width ? canvas.width : x + w;
    int y1 = y + h > canvas.height ? canvas.height : y + h;
    for (int py = y0; py < y1; py++) {
        for (int px = x0; px < x1; px++) blendPixel(&canvas.pixels[py * canvas.stride + px], color, alpha);
    }
}

void fillRoundRect(Canvas& canvas, int x, int y, int w, int h, int radius, Color color) {
    for (int row = 0; row < h; row++) {
        int py = y + row;
        if (py < 0 || py >= canvas.height) continue;
        for (int col = 0; col < w; col++) {
            int px = x + col;
            if (px < 0 || px >= canvas.width) continue;
            // Distance past the corner circle, antialiased over one pixel.
            float dx = col < radius ? radius - col - 0.5f : col >= w - radius ? col - (w - radius) + 0.5f : 0;
            float dy = row < radius ? radius - row - 0.5f : row >= h - radius ? row - (h - radius) + 0.5f : 0;
            int alpha = 255;
            if (dx > 0 && dy > 0) {
                float edge = radius - sqrtf(dx * dx + dy * dy) + 0.5f;
                alpha = edge <= 0 ? 0 : edge >= 1 ? 255 : (int)(edge * 255);
            }
            blendPixel(&canvas.pixels[py * canvas.stride + px], color, alpha);
        }
    }
}

void fillCircle(Canvas& canvas, int cx, int cy, int radius, Color color) {
    fillRoundRect(canvas, cx - radius, cy - radius, radius * 2, radius * 2, radius, color);
}

void strokePath(Canvas& canvas, const float* xy, int count, float width, Color color) {
    if (count < 2) return;
    const float half = width / 2;
    float left = xy[0], right = xy[0], top = xy[1], bottom = xy[1];
    for (int i = 1; i < count; i++) {
        left = fminf(left, xy[i * 2]);
        right = fmaxf(right, xy[i * 2]);
        top = fminf(top, xy[i * 2 + 1]);
        bottom = fmaxf(bottom, xy[i * 2 + 1]);
    }
    const int x0 = (int)fmaxf(floorf(left - half - 1), 0), y0 = (int)fmaxf(floorf(top - half - 1), 0);
    const int x1 = (int)fminf(ceilf(right + half + 1), (float)canvas.width);
    const int y1 = (int)fminf(ceilf(bottom + half + 1), (float)canvas.height);
    for (int py = y0; py < y1; py++) {
        for (int px = x0; px < x1; px++) {
            // The nearest point of the whole path decides the pixel, so it is
            // blended once however many segments pass by it.
            const float cx = px + 0.5f, cy = py + 0.5f;
            float nearest = 1e12f;
            for (int i = 0; i + 1 < count; i++) {
                const float ax = xy[i * 2], ay = xy[i * 2 + 1];
                const float dx = xy[i * 2 + 2] - ax, dy = xy[i * 2 + 3] - ay;
                const float length = dx * dx + dy * dy;
                float along = length > 0 ? ((cx - ax) * dx + (cy - ay) * dy) / length : 0;
                along = along < 0 ? 0 : along > 1 ? 1 : along;
                const float ex = cx - (ax + along * dx), ey = cy - (ay + along * dy);
                nearest = fminf(nearest, ex * ex + ey * ey);
            }
            const float edge = half - sqrtf(nearest) + 0.5f;
            blendPixel(&canvas.pixels[py * canvas.stride + px], color,
                       edge <= 0 ? 0 : edge >= 1 ? 255 : (int)(edge * 255));
        }
    }
}

void blitRgba(Canvas& canvas, const uint8_t* rgba, int w, int h, int x, int y) {
    for (int row = 0; row < h; row++) {
        int py = y + row;
        if (py < 0 || py >= canvas.height) continue;
        for (int col = 0; col < w; col++) {
            int px = x + col;
            if (px < 0 || px >= canvas.width) continue;
            const uint8_t* src = rgba + ((size_t)row * w + col) * 4;
            Color color = (uint32_t)src[0] | (uint32_t)src[1] << 8 | (uint32_t)src[2] << 16;
            blendPixel(&canvas.pixels[py * canvas.stride + px], color, src[3]);
        }
    }
}

int textWidth(const Fonts& fonts, const std::string& utf8, float size) {
    return (int)ceilf(layoutLine(NULL, fonts, utf8, 0, 0, size, 0));
}

int drawText(Canvas& canvas, const Fonts& fonts, const std::string& utf8, int x, int baseline, float size,
             Color color) {
    return (int)ceilf(layoutLine(&canvas, fonts, utf8, (float)x, baseline, size, color));
}

int drawParagraph(Canvas& canvas, const Fonts& fonts, const std::string& utf8, int x, int baseline, int maxWidth,
                  float size, int lineHeight, Color color) {
    // A piece runs to the next space or U+200B; what ended the piece before
    // it is what joins the two on one line: a space, or nothing.
    std::string line, joiner;
    size_t start = 0;
    while (start < utf8.size()) {
        const size_t space = utf8.find(' ', start), zwsp = utf8.find(kZeroWidthSpaceUtf8, start);
        size_t end = space < zwsp ? space : zwsp;
        if (end == std::string::npos) end = utf8.size();
        std::string word = utf8.substr(start, end - start);
        const bool atSpace = end == space;
        start = end == utf8.size() ? end : end + (atSpace ? 1 : 3);
        if (word.empty()) continue;
        std::string candidate = line.empty() ? word : line + joiner + word;
        joiner = atSpace ? " " : "";
        if (!line.empty() && textWidth(fonts, candidate, size) > maxWidth) {
            drawText(canvas, fonts, line, x, baseline, size, color);
            baseline += lineHeight;
            line = word;
        } else {
            line = candidate;
        }
    }
    if (!line.empty()) drawText(canvas, fonts, line, x, baseline, size, color);
    return baseline;
}

bool drawQr(Canvas& canvas, const std::string& text, int x, int y, int size) {
    uint8_t qr[qrcodegen_BUFFER_LEN_MAX];
    uint8_t scratch[qrcodegen_BUFFER_LEN_MAX];
    if (!qrcodegen_encodeText(text.c_str(), scratch, qr, qrcodegen_Ecc_MEDIUM, qrcodegen_VERSION_MIN,
                              qrcodegen_VERSION_MAX, qrcodegen_Mask_AUTO, true)) {
        return false;
    }
    const int modules = qrcodegen_getSize(qr);
    const int quiet = 3;
    const int scale = size / (modules + quiet * 2);
    const int drawn = scale * modules;
    const int offset = (size - drawn) / 2;
    fillRoundRect(canvas, x, y, size, size, size / 16, rgb(0xFFFFFF));
    for (int row = 0; row < modules; row++) {
        for (int col = 0; col < modules; col++) {
            if (qrcodegen_getModule(qr, col, row)) {
                fillRect(canvas, x + offset + col * scale, y + offset + row * scale, scale, scale, rgb(0x000000));
            }
        }
    }
    return true;
}

}  // namespace app
