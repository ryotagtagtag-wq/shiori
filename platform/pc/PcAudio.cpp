#include "platform/pc/PcAudio.hpp"

#include <SDL2/SDL.h>

#include "assets/sfx/swing_adpcm.hpp"
#include "assets/sfx/magic1_adpcm.hpp"
#include "assets/sfx/coin_adpcm.hpp"
#include "assets/sfx/door_adpcm.hpp"
#include "assets/sfx/interface1_adpcm.hpp"

#include <cstdint>
#include <vector>

namespace shiori::platform::pc {

namespace {

constexpr int kAudioFreq = 44100;
constexpr int kAudioSamples = 512;

} // namespace

PcAudio::PcAudio() {
    if (SDL_WasInit(SDL_INIT_AUDIO) == 0) {
        if (SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) {
            return;
        }
    }
    m_lock = SDL_CreateMutex();
    if (m_lock == nullptr) {
        return;
    }
    SDL_AudioSpec want{};
    SDL_AudioSpec have{};
    want.freq = kAudioFreq;
    want.format = AUDIO_S16SYS;
    want.channels = 1;
    want.samples = kAudioSamples;
    want.callback = audioCallback;
    want.userdata = this;
    m_device = SDL_OpenAudioDevice(nullptr, 0, &want, &have, 0);
    if (m_device != 0) {
        SDL_PauseAudioDevice(m_device, 0);
    }
}

PcAudio::~PcAudio() {
    if (m_device != 0) {
        SDL_CloseAudioDevice(m_device);
        m_device = 0;
    }
    if (m_lock != nullptr) {
        SDL_DestroyMutex(static_cast<SDL_mutex*>(m_lock));
        m_lock = nullptr;
    }
}

void PcAudio::decodeAsset(const std::uint8_t* data, std::uint32_t size,
                          std::vector<std::int16_t>& out) {
    out.clear();
    m_decoder.reset();
    std::uint32_t offset = 0;
    while (offset < size) {
        const std::uint8_t count = m_decoder.decodeByte(data[offset]);
        ++offset;
        const std::uint16_t total = m_decoder.sampleCount();
        for (std::uint8_t s = 0; s < count; ++s) {
            out.push_back(
                m_decoder.getSample(static_cast<std::uint16_t>(total - count + s)));
        }
    }
    m_decoder.clear();
}

void PcAudio::playSfx(std::uint16_t id) {
    const std::uint8_t* data = nullptr;
    std::uint32_t size = 0;

    switch (id) {
        case 0:
            data = swing_adpcm;
            size = swing_adpcm_size;
            break;
        case 1:
            data = magic1_adpcm;
            size = magic1_adpcm_size;
            break;
        case 2:
            data = coin_adpcm;
            size = coin_adpcm_size;
            break;
        case 3:
            data = door_adpcm;
            size = door_adpcm_size;
            break;
        case 4:
            data = interface1_adpcm;
            size = interface1_adpcm_size;
            break;
        default:
            return;
    }

    std::vector<std::int16_t> pcm;
    decodeAsset(data, size, pcm);
    if (pcm.empty()) {
        return;
    }

    SDL_LockMutex(static_cast<SDL_mutex*>(m_lock));
    if (m_queueCount >= kMaxQueue) {
        for (int i = 1; i < kMaxQueue; ++i) {
            m_queue[i - 1] = m_queue[i];
        }
        --m_queueCount;
    }
    m_queue[m_queueCount].samples = std::move(pcm);
    m_queue[m_queueCount].playPos = 0;
    ++m_queueCount;
    SDL_UnlockMutex(static_cast<SDL_mutex*>(m_lock));
}

void PcAudio::playBgm(std::uint16_t id) {
    m_bgmId = id;
}

void PcAudio::stopBgm() {
    m_bgmId = 0;
}

void PcAudio::audioCallback(void* userdata, std::uint8_t* stream, int len) {
    PcAudio* self = static_cast<PcAudio*>(userdata);
    const int frameCount = len / static_cast<int>(sizeof(std::int16_t));
    std::int16_t* dst = reinterpret_cast<std::int16_t*>(stream);

    SDL_LockMutex(static_cast<SDL_mutex*>(self->m_lock));
    for (int i = 0; i < frameCount; ++i) {
        std::int32_t mix = 0;
        int active = 0;
        for (int c = 0; c < self->m_queueCount; ++c) {
            Chunk& ch = self->m_queue[c];
            if (ch.playPos < static_cast<std::uint32_t>(ch.samples.size())) {
                mix += ch.samples[ch.playPos];
                ch.playPos++;
                active++;
            }
        }
        dst[i] = active == 0 ? 0 : static_cast<std::int16_t>(mix / active);
    }
    int write = 0;
    for (int c = 0; c < self->m_queueCount; ++c) {
        if (self->m_queue[c].playPos <
            static_cast<std::uint32_t>(self->m_queue[c].samples.size())) {
            if (write != c) {
                self->m_queue[write] = self->m_queue[c];
            }
            write++;
        }
    }
    self->m_queueCount = write;
    SDL_UnlockMutex(static_cast<SDL_mutex*>(self->m_lock));
}

} // namespace shiori::platform::pc
