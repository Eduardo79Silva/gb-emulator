#pragma once

#include <cstdint>

namespace gb {

enum class Regs { A, B, C, D, E, F, H, L, HL };

enum class Regs16 { AF, BC, DE, HL, SP };

enum class Flags { Z, N, H, C };

class Cpu {
public:
  Cpu();

  std::uint8_t get_r8(Regs r) const;
  void set_r8(Regs r, uint8_t val);

  std::uint16_t get_r16(Regs16 r) const;
  void set_r16(Regs16 r, uint16_t val);

  bool get_flag(Flags f) const;
  void set_flag(Flags f, bool val);

  uint8_t read_ram(uint16_t addr) const;
  void write_ram(uint16_t addr, uint8_t val);

  uint8_t fetch();
  uint16_t fetch_u16();

  void dec_r16(Regs16 r);
  void inc_r16(Regs16 r);

  void dec_r8(Regs r);
  void inc_r8(Regs r);

  void and_a_u8(uint8_t val);
  void or_a_u8(uint8_t val);
  void xor_a_u8(uint8_t val);
  void add_a_u8(uint8_t val, bool adc);
  void sub_a_u8(uint8_t val, bool sdc);

private:
  std::uint16_t pc;
  std::uint16_t sp;

  std::uint8_t a;
  std::uint8_t b;
  std::uint8_t c;
  std::uint8_t d;
  std::uint8_t e;
  std::uint8_t f;
  std::uint8_t h;
  std::uint8_t l;
};

} // namespace gb
