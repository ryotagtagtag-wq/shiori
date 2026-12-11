#ifndef SHIORI_PLATFORM_PC_PCAUDIO_HPP
#define SHIORI_PLATFORM_PC_PCAUDIO_HPP

#include <cstdint>
#include <vector>

#include "core/audio/ImaAdpcmDecoder.hpp"
#include "hal/IAudio.hpp"

namespace shiori::platform::pc {

class PcAudio : public hal::IAudio {
public:
    PcAudio();
    ~PcAudio() override;

    void playSfx(std::uint16_t id) override;
    void playBgm(std::uint16_t id) override;
    void stopBgm() override;

private:
    static void audioCallback(void* userdata, std::uint8_t* stream, int len);
    void decodeAsset(const std::uint8_t* data, std::uint32_t size,
                     std::vector<std::int16_t>& out);

    std::uint32_t m_device = 0;
    void* m_lock = nullptr;

    struct Chunk {
        std::vector<std::int16_t> samples;
        std::uint32_t playPos = 0;
    };
    static constexpr int kMaxQueue = 16;
    Chunk m_queue[kMaxQueue] = {};
    int m_queueCount = 0;

    std::uint16_t m_bgmId = 0;
    audio::ImaAdpcmDecoder m_decoder;
};

} // namespace shiori::platform::pc

#endif
