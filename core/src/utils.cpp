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

bool check_c_carry_u8(std::uint8_t lhs, std::uint8_t rhs) {
  return (static_cast<std::uint16_t>(lhs) + rhs) > 0xFF;
}

bool check_c_carry_u16(std::uint16_t lhs, std::uint16_t rhs) {
  return (static_cast<std::uint32_t>(lhs) + rhs) > 0xFFFF;
}

bool check_c_borrow_u8(std::uint8_t lhs, std::uint8_t rhs) { return lhs < rhs; }

bool check_c_borrow_u16(std::uint16_t lhs, std::uint16_t rhs) {
  return lhs < rhs;
}

bool check_h_carry_u8(std::uint8_t lhs, std::uint8_t rhs) {
  return (((lhs & 0xF) + (rhs & 0xF)) & 0xF0) != 0;
}

bool check_h_carry_u16(std::uint16_t lhs, std::uint16_t rhs) {
  return (((lhs & 0xFFF) + (rhs & 0xFFF)) & 0xF000) != 0;
}

bool check_h_borrow_u8(std::uint8_t lhs, std::uint8_t rhs) {
  return (lhs & 0xF) < (rhs & 0xF);
}

bool check_h_borrow_u16(std::uint16_t lhs, std::uint16_t rhs) {
  return (lhs & 0xFFF) < (rhs & 0xFFF);
}

} // namespace gb
