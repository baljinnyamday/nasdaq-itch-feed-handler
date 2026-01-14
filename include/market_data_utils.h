#pragma once

#include <bit>
#include <cstdint>
#include <array>
#include <string_view>

namespace itch {

inline uint16_t swap16(uint16_t val) {
    return std::byteswap(val);
}

inline uint32_t swap32(uint32_t val) {
    return std::byteswap(val);
}

inline uint64_t swap64(uint64_t val) {
    return std::byteswap(val);
}

inline uint64_t read_timestamp(const uint8_t* ts) {
    return (static_cast<uint64_t>(ts[0]) << 40) |
           (static_cast<uint64_t>(ts[1]) << 32) |
           (static_cast<uint64_t>(ts[2]) << 24) |
           (static_cast<uint64_t>(ts[3]) << 16) |
           (static_cast<uint64_t>(ts[4]) << 8)  |
           (static_cast<uint64_t>(ts[5]));
}

constexpr uint32_t PRICE_SCALE = 10000;

inline double price_to_double(uint32_t raw_price) {
    return static_cast<double>(swap32(raw_price)) / PRICE_SCALE;
}

inline uint32_t double_to_price(double price) {
    return swap32(static_cast<uint32_t>(price * PRICE_SCALE));
}

template<std::size_t N>
inline std::string_view to_string_view(const std::array<char, N>& arr) {
    std::size_t len = N;
    while (len > 0 && arr[len - 1] == ' ') {
        --len;
    }
    return std::string_view(arr.data(), len);
}

inline uint64_t ns_to_seconds(uint64_t ns) {
    return ns / 1'000'000'000ULL;
}

inline uint64_t ns_to_millis(uint64_t ns) {
    return ns / 1'000'000ULL;
}

inline uint64_t ns_to_micros(uint64_t ns) {
    return ns / 1'000ULL;
}

}
