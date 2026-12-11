#ifndef SHIORI_PLATFORM_PC_PCDISPLAY_HPP
#define SHIORI_PLATFORM_PC_PCDISPLAY_HPP

#include <cstdint>

#include "hal/IDisplay.hpp"

namespace shiori::platform::pc {

class PcDisplay : public hal::IDisplay {
public:
    PcDisplay();
    ~PcDisplay() override;

    void clear() override;
    void drawTile(std::int16_t x, std::int16_t y, std::uint16_t tileId) override;
    void drawSprite(std::int16_t x, std::int16_t y, std::uint16_t spriteId) override;
    void present() override;

    bool isOk() const;

private:
    static constexpr std::int16_t kLogicalW = 160;
    static constexpr std::int16_t kLogicalH = 128;
    static constexpr std::int16_t kScale = 4;

    void* m_window = nullptr;
    void* m_renderer = nullptr;
    void* m_texture = nullptr;
    std::uint8_t m_pixels[kLogicalH * kLogicalW * 3] = {};
    bool m_ok = false;

    void setPixel(std::int16_t x, std::int16_t y, std::uint8_t r, std::uint8_t g, std::uint8_t b);
    void fillRect(std::int16_t x, std::int16_t y, std::int16_t w, std::int16_t h,
                  std::uint8_t r, std::uint8_t g, std::uint8_t b);
};

} // namespace shiori::platform::pc

#endif
