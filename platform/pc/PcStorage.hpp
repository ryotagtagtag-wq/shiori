#ifndef SHIORI_PLATFORM_PC_PCSTORAGE_HPP
#define SHIORI_PLATFORM_PC_PCSTORAGE_HPP

#include <cstddef>
#include <cstdint>
#include <string>

#include "hal/IStorage.hpp"

namespace shiori::platform::pc {

class PcStorage : public hal::IStorage {
public:
    explicit PcStorage(const char* baseDir = "saves");

    bool load(std::uint8_t slot, void* buffer, std::size_t size) override;
    bool save(std::uint8_t slot, const void* buffer, std::size_t size) override;
    bool exists(std::uint8_t slot) const override;

private:
    std::string m_baseDir;

    std::string slotPath(std::uint8_t slot) const;
    bool ensureDir() const;
};

} // namespace shiori::platform::pc

#endif
