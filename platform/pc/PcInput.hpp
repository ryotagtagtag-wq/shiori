#ifndef SHIORI_PLATFORM_PC_PCINPUT_HPP
#define SHIORI_PLATFORM_PC_PCINPUT_HPP

#include <cstddef>
#include <cstdint>

#include "hal/IInput.hpp"

namespace shiori::platform::pc {

class PcInput : public hal::IInput {
public:
    PcInput();
    ~PcInput() override;

    void update() override;
    bool pressed(hal::Button b) const override;
    bool triggered(hal::Button b) const override;
    bool released(hal::Button b) const override;

    bool shouldQuit() const;

private:
    [[maybe_unused]] bool m_current[static_cast<std::size_t>(hal::Button::Count)] = {};
    [[maybe_unused]] bool m_previous[static_cast<std::size_t>(hal::Button::Count)] = {};
    bool m_quit = false;
    void* m_controller = nullptr;

    void setButton(hal::Button b, bool value);
    bool mapKey(int scancode, hal::Button& out) const;
    void updateGamepad();
};

} // namespace shiori::platform::pc

#endif
