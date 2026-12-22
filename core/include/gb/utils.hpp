#pragma once

#include <cstdint>

namespace gb {

std::uint16_t merge_bytes(std::uint8_t high, std::uint8_t low);

std::uint8_t high_byte(std::uint16_t val);
std::uint8_t low_byte(std::uint16_t val);

bool check_c_carry_u8(std::uint8_t lhs, std::uint8_t rhs);
bool check_c_carry_u16(std::uint16_t lhs, std::uint16_t rhs);

bool check_c_borrow_u8(std::uint8_t lhs, std::uint8_t rhs);
bool check_c_borrow_u16(std::uint16_t lhs, std::uint16_t rhs);

bool check_h_carry_u8(std::uint8_t lhs, std::uint8_t rhs);
bool check_h_carry_u16(std::uint16_t lhs, std::uint16_t rhs);

bool check_h_borrow_u8(std::uint8_t lhs, std::uint8_t rhs);
bool check_h_borrow_u16(std::uint16_t lhs, std::uint16_t rhs);

} // namespace gb
