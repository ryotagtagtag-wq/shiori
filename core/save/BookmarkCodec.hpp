#ifndef SHIORI_CORE_SAVE_BOOKMARK_CODEC_HPP
#define SHIORI_CORE_SAVE_BOOKMARK_CODEC_HPP

#include <cstddef>
#include <cstdint>
#include <cstring>

#include "core/save/Bookmark.hpp"

namespace shiori::save {

inline std::size_t bookmarkSerialize(const Bookmark& b, std::uint8_t* out) {
    if (out == nullptr) {
        return 0;
    }
    std::memcpy(out, &b, sizeof(b));
    return sizeof(b);
}

inline bool bookmarkDeserialize(Bookmark& b, const std::uint8_t* data, std::size_t size) {
    if (data == nullptr || size != sizeof(b)) {
        return false;
    }
    std::memcpy(&b, data, sizeof(b));
    return true;
}

} // namespace shiori::save

#endif
