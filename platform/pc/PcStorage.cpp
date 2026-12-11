#include "platform/pc/PcStorage.hpp"

#include <cstdio>
#include <cstring>
#include <filesystem>
#include <string>

namespace shiori::platform::pc {

namespace {

constexpr char kMagic[4] = {'S', 'H', 'I', 'O'};
constexpr std::uint32_t kVersion = 1;

#pragma pack(push, 1)
struct SaveHeader {
    char magic[4];
    std::uint32_t version;
    std::uint32_t payloadSize;
};
#pragma pack(pop)

} // namespace

PcStorage::PcStorage(const char* baseDir) : m_baseDir(baseDir) {}

std::string PcStorage::slotPath(std::uint8_t slot) const {
    char buf[64];
    std::snprintf(buf, sizeof(buf), "slot%02d.sav", static_cast<int>(slot));
    return m_baseDir + "/" + buf;
}

bool PcStorage::ensureDir() const {
    std::error_code ec;
    return std::filesystem::create_directories(m_baseDir, ec);
}

bool PcStorage::load(std::uint8_t slot, void* buffer, std::size_t size) {
    if (buffer == nullptr) {
        return false;
    }
    std::FILE* fp = std::fopen(slotPath(slot).c_str(), "rb");
    if (fp == nullptr) {
        return false;
    }
    SaveHeader header{};
    if (std::fread(&header, sizeof(header), 1, fp) != 1) {
        std::fclose(fp);
        return false;
    }
    if (std::memcmp(header.magic, kMagic, 4) != 0 || header.version != kVersion) {
        std::fclose(fp);
        return false;
    }
    std::size_t readSize = header.payloadSize;
    if (readSize > size) {
        readSize = size;
    }
    if (readSize > 0 && std::fread(buffer, 1, readSize, fp) != readSize) {
        std::fclose(fp);
        return false;
    }
    std::fclose(fp);
    return true;
}

bool PcStorage::save(std::uint8_t slot, const void* buffer, std::size_t size) {
    if (buffer == nullptr || !ensureDir()) {
        return false;
    }
    SaveHeader header{};
    std::memcpy(header.magic, kMagic, 4);
    header.version = kVersion;
    header.payloadSize = static_cast<std::uint32_t>(size);

    std::FILE* fp = std::fopen(slotPath(slot).c_str(), "wb");
    if (fp == nullptr) {
        return false;
    }
    bool ok = true;
    if (std::fwrite(&header, sizeof(header), 1, fp) != 1) {
        ok = false;
    }
    if (size > 0 && std::fwrite(buffer, 1, size, fp) != size) {
        ok = false;
    }
    if (std::fclose(fp) != 0) {
        ok = false;
    }
    return ok;
}

bool PcStorage::exists(std::uint8_t slot) const {
    std::FILE* fp = std::fopen(slotPath(slot).c_str(), "rb");
    if (fp == nullptr) {
        return false;
    }
    std::fclose(fp);
    return true;
}

} // namespace shiori::platform::pc
