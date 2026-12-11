#include "platform/pc/PcInput.hpp"

#include <SDL2/SDL.h>

#include <cstdint>

namespace shiori::platform::pc {

PcInput::PcInput() {
    for (std::size_t i = 0; i < static_cast<std::size_t>(hal::Button::Count); ++i) {
        m_current[i] = false;
        m_previous[i] = false;
    }
    if (SDL_WasInit(SDL_INIT_GAMECONTROLLER) == 0) {
        SDL_InitSubSystem(SDL_INIT_GAMECONTROLLER);
    }
}

PcInput::~PcInput() {
    if (m_controller != nullptr) {
        SDL_GameControllerClose(static_cast<SDL_GameController*>(m_controller));
        m_controller = nullptr;
    }
}

void PcInput::setButton(hal::Button b, bool value) {
    std::size_t idx = static_cast<std::size_t>(b);
    if (idx < static_cast<std::size_t>(hal::Button::Count)) {
        m_current[idx] = value;
    }
}

bool PcInput::mapKey(int scancode, hal::Button& out) const {
    switch (scancode) {
        case SDL_SCANCODE_UP:
        case SDL_SCANCODE_W:
            out = hal::Button::Up;
            return true;
        case SDL_SCANCODE_DOWN:
        case SDL_SCANCODE_S:
            out = hal::Button::Down;
            return true;
        case SDL_SCANCODE_LEFT:
        case SDL_SCANCODE_A:
            out = hal::Button::Left;
            return true;
        case SDL_SCANCODE_RIGHT:
        case SDL_SCANCODE_D:
            out = hal::Button::Right;
            return true;
        case SDL_SCANCODE_Z:
            out = hal::Button::A;
            return true;
        case SDL_SCANCODE_X:
            out = hal::Button::B;
            return true;
        case SDL_SCANCODE_RETURN:
        case SDL_SCANCODE_KP_ENTER:
        case SDL_SCANCODE_ESCAPE:
            out = hal::Button::Menu;
            return true;
        default:
            return false;
    }
}

void PcInput::updateGamepad() {
    if (m_controller == nullptr) {
        for (int i = 0; i < SDL_NumJoysticks(); ++i) {
            if (SDL_IsGameController(i)) {
                m_controller = SDL_GameControllerOpen(i);
                if (m_controller != nullptr) {
                    break;
                }
            }
        }
    }
    if (m_controller == nullptr) {
        return;
    }
    auto setAxisButton = [this](hal::Button b, Sint16 value, Sint16 threshold) {
        setButton(b, value > threshold || value < -threshold);
    };
    setAxisButton(hal::Button::Up,
                  SDL_GameControllerGetAxis(static_cast<SDL_GameController*>(m_controller),
                                            SDL_CONTROLLER_AXIS_LEFTY), -8000);
    setAxisButton(hal::Button::Down,
                  SDL_GameControllerGetAxis(static_cast<SDL_GameController*>(m_controller),
                                            SDL_CONTROLLER_AXIS_LEFTY), 8000);
    setAxisButton(hal::Button::Left,
                  SDL_GameControllerGetAxis(static_cast<SDL_GameController*>(m_controller),
                                            SDL_CONTROLLER_AXIS_LEFTX), -8000);
    setAxisButton(hal::Button::Right,
                  SDL_GameControllerGetAxis(static_cast<SDL_GameController*>(m_controller),
                                            SDL_CONTROLLER_AXIS_LEFTX), 8000);

    setButton(hal::Button::A,
              SDL_GameControllerGetButton(static_cast<SDL_GameController*>(m_controller),
                                          SDL_CONTROLLER_BUTTON_A) == 1);
    setButton(hal::Button::B,
              SDL_GameControllerGetButton(static_cast<SDL_GameController*>(m_controller),
                                          SDL_CONTROLLER_BUTTON_B) == 1);
    setButton(hal::Button::Menu,
              SDL_GameControllerGetButton(static_cast<SDL_GameController*>(m_controller),
                                          SDL_CONTROLLER_BUTTON_START) == 1 ||
                  SDL_GameControllerGetButton(static_cast<SDL_GameController*>(m_controller),
                                              SDL_CONTROLLER_BUTTON_BACK) == 1);
}

void PcInput::update() {
    for (std::size_t i = 0; i < static_cast<std::size_t>(hal::Button::Count); ++i) {
        m_previous[i] = m_current[i];
    }

    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            m_quit = true;
        } else if (event.type == SDL_KEYDOWN || event.type == SDL_KEYUP) {
            hal::Button b = hal::Button::Count;
            if (mapKey(event.key.keysym.scancode, b)) {
                setButton(b, event.type == SDL_KEYDOWN);
            }
        }
    }

    updateGamepad();
}

bool PcInput::pressed(hal::Button b) const {
    std::size_t idx = static_cast<std::size_t>(b);
    if (idx >= static_cast<std::size_t>(hal::Button::Count)) {
        return false;
    }
    return m_current[idx];
}

bool PcInput::triggered(hal::Button b) const {
    std::size_t idx = static_cast<std::size_t>(b);
    if (idx >= static_cast<std::size_t>(hal::Button::Count)) {
        return false;
    }
    return m_current[idx] && !m_previous[idx];
}

bool PcInput::released(hal::Button b) const {
    std::size_t idx = static_cast<std::size_t>(b);
    if (idx >= static_cast<std::size_t>(hal::Button::Count)) {
        return false;
    }
    return !m_current[idx] && m_previous[idx];
}

bool PcInput::shouldQuit() const {
    return m_quit;
}

} // namespace shiori::platform::pc
