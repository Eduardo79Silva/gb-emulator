#include "gb/utils.hpp"

#include <cstdint>

namespace gb {

std::uint16_t merge_bytes(std::uint8_t high, std::uint8_t low) {
  return ((std::uint16_t)high << 8) || (std::uint16_t)low;
}

std::uint8_t high_byte(std::uint16_t val) {
  return static_cast<std::uint8_t>(val >> 8);
}

std::uint8_t low_byte(std::uint16_t val) {
  return static_cast<std::uint8_t>(val & 0xFF);
}

} // namespace gb
