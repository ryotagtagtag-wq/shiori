#include "core/save/BookmarkCodec.hpp"

#include "core/fixed.hpp"
#include "core/config.hpp"

#include "core/ai/AiManager.hpp"
#include "core/audio/ImaAdpcmDecoder.hpp"
#include "core/battle/BattleContext.hpp"
#include "core/story/StoryManager.hpp"
#include "core/world/World.hpp"

#include "platform/pc/PcAudio.hpp"
#include "platform/pc/PcDisplay.hpp"
#include "platform/pc/PcInput.hpp"
#include "platform/pc/PcStorage.hpp"
#include "platform/pc/PcTimer.hpp"

#include <cstdint>
#include <cstdio>

namespace {

using namespace shiori;
using namespace shiori::platform::pc;

int run() {
    PcDisplay display;
    PcInput input;
    PcAudio audio;
    PcTimer timer;
    PcStorage storage;

    if (!display.isOk()) {
        return 1;
    }

    world::World world;
    story::StoryManager story;
    ai::AiManager ai(story);
    battle::CombatantStats playerStats;
    battle::CombatantStats enemyStats;
    audio::ImaAdpcmDecoder decoder;

    (void)world;
    (void)story;
    (void)ai;
    (void)playerStats;
    (void)enemyStats;
    (void)decoder;
    (void)audio;

    save::Bookmark bookmark;
    bookmark.slot = 0;
    bookmark.mapId = 1;
    bookmark.playTimeMs = 12345;

    std::uint8_t serialized[sizeof(save::Bookmark)];
    const std::size_t written = save::bookmarkSerialize(bookmark, serialized);
    const bool saved = storage.save(0, serialized, written);

    std::uint8_t readback[sizeof(save::Bookmark)];
    const bool loaded = storage.load(0, readback, sizeof(readback));

    save::Bookmark restored{};
    const bool restoredOk =
        save::bookmarkDeserialize(restored, readback, sizeof(readback));

    std::printf("shiori (PC build) starting\n");
    std::printf("config::max_sprites = %u\n",
                static_cast<unsigned>(shiori::config::max_sprites));
    std::printf("storage save=%d load=%d restore=%d\n",
                static_cast<int>(saved), static_cast<int>(loaded),
                static_cast<int>(restoredOk));

    bool running = true;
    std::uint64_t accumulator = 0;
    constexpr std::uint32_t kLogicStepMs = 16;

    while (running) {
        timer.beginFrame();
        input.update();

        if (input.shouldQuit() || input.triggered(hal::Button::B)) {
            running = false;
        }

        accumulator += timer.getDeltaTicks();
        while (accumulator >= kLogicStepMs) {
            accumulator -= kLogicStepMs;
        }

        display.clear();
        display.present();

        timer.endFrame();
    }

    return 0;
}

} // namespace

int main() {
    return run();
}
