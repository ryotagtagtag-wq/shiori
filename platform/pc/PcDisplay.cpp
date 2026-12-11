#include "platform/pc/PcDisplay.hpp"

#include <SDL2/SDL.h>

#include <cstdint>
#include <cstring>

namespace shiori::platform::pc {

PcDisplay::PcDisplay() {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        return;
    }
    m_window = SDL_CreateWindow("shiori", SDL_WINDOWPOS_CENTERED,
                                SDL_WINDOWPOS_CENTERED,
                                kLogicalW * kScale, kLogicalH * kScale,
                                SDL_WINDOW_SHOWN);
    if (m_window == nullptr) {
        SDL_Quit();
        return;
    }
    m_renderer = SDL_CreateRenderer(static_cast<SDL_Window*>(m_window), -1,
                                    SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (m_renderer == nullptr) {
        SDL_DestroyWindow(static_cast<SDL_Window*>(m_window));
        SDL_Quit();
        return;
    }
    m_texture = SDL_CreateTexture(static_cast<SDL_Renderer*>(m_renderer),
                                  SDL_PIXELFORMAT_RGB24, SDL_TEXTUREACCESS_STREAMING,
                                  kLogicalW, kLogicalH);
    if (m_texture == nullptr) {
        SDL_DestroyRenderer(static_cast<SDL_Renderer*>(m_renderer));
        SDL_DestroyWindow(static_cast<SDL_Window*>(m_window));
        SDL_Quit();
        return;
    }
    m_ok = true;
}

PcDisplay::~PcDisplay() {
    if (m_texture != nullptr) {
        SDL_DestroyTexture(static_cast<SDL_Texture*>(m_texture));
    }
    if (m_renderer != nullptr) {
        SDL_DestroyRenderer(static_cast<SDL_Renderer*>(m_renderer));
    }
    if (m_window != nullptr) {
        SDL_DestroyWindow(static_cast<SDL_Window*>(m_window));
    }
    SDL_Quit();
}

bool PcDisplay::isOk() const {
    return m_ok;
}

void PcDisplay::setPixel(std::int16_t x, std::int16_t y, std::uint8_t r,
                         std::uint8_t g, std::uint8_t b) {
    if (x < 0 || x >= kLogicalW || y < 0 || y >= kLogicalH) {
        return;
    }
    std::size_t offset = (static_cast<std::size_t>(y) * kLogicalW +
                          static_cast<std::size_t>(x)) * 3;
    m_pixels[offset] = r;
    m_pixels[offset + 1] = g;
    m_pixels[offset + 2] = b;
}

void PcDisplay::fillRect(std::int16_t x, std::int16_t y, std::int16_t w,
                         std::int16_t h, std::uint8_t r, std::uint8_t g,
                         std::uint8_t b) {
    std::int16_t x0 = x < 0 ? 0 : x;
    std::int16_t y0 = y < 0 ? 0 : y;
    std::int16_t x1 = x + w;
    std::int16_t y1 = y + h;
    if (x1 > kLogicalW) x1 = kLogicalW;
    if (y1 > kLogicalH) y1 = kLogicalH;
    for (std::int16_t cy = y0; cy < y1; ++cy) {
        for (std::int16_t cx = x0; cx < x1; ++cx) {
            setPixel(cx, cy, r, g, b);
        }
    }
}

void PcDisplay::clear() {
    fillRect(0, 0, kLogicalW, kLogicalH, 0, 0, 0);
}

void PcDisplay::drawTile(std::int16_t x, std::int16_t y, std::uint16_t tileId) {
    std::uint8_t r = static_cast<std::uint8_t>((tileId * 31u + 17u) % 256u);
    std::uint8_t g = static_cast<std::uint8_t>((tileId * 71u + 13u) % 256u);
    std::uint8_t b = static_cast<std::uint8_t>((tileId * 131u + 5u) % 256u);
    fillRect(x, y, 8, 8, r, g, b);
}

void PcDisplay::drawSprite(std::int16_t x, std::int16_t y, std::uint16_t spriteId) {
    std::uint8_t r = static_cast<std::uint8_t>((spriteId * 31u + 17u) % 256u);
    std::uint8_t g = static_cast<std::uint8_t>((spriteId * 71u + 13u) % 256u);
    std::uint8_t b = static_cast<std::uint8_t>((spriteId * 131u + 5u) % 256u);
    std::uint8_t br = static_cast<std::uint8_t>((r + 90) > 255 ? 255 : r + 90);
    std::uint8_t bg = static_cast<std::uint8_t>((g + 90) > 255 ? 255 : g + 90);
    std::uint8_t bb = static_cast<std::uint8_t>((b + 90) > 255 ? 255 : b + 90);
    fillRect(x + 1, y + 1, 14, 14, br, bg, bb);
    fillRect(x, y, 16, 1, r, g, b);
    fillRect(x, y + 15, 16, 1, r, g, b);
    fillRect(x, y, 1, 16, r, g, b);
    fillRect(x + 15, y, 1, 16, r, g, b);
}

void PcDisplay::present() {
    if (!m_ok) {
        return;
    }
    SDL_UpdateTexture(static_cast<SDL_Texture*>(m_texture), nullptr, m_pixels,
                      kLogicalW * 3);
    SDL_RenderClear(static_cast<SDL_Renderer*>(m_renderer));
    SDL_RenderCopy(static_cast<SDL_Renderer*>(m_renderer),
                   static_cast<SDL_Texture*>(m_texture), nullptr, nullptr);
    SDL_RenderPresent(static_cast<SDL_Renderer*>(m_renderer));
}

} // namespace shiori::platform::pc
