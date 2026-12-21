#pragma once

#include <cstdint>

namespace gb {

std::uint16_t merge_bytes(std::uint8_t high, std::uint8_t low);

std::uint8_t high_byte(std::uint16_t val);
std::uint8_t low_byte(std::uint16_t val);

} // namespace gb
