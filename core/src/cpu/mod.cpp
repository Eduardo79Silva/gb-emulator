#include "gb/cpu/mod.hpp"

#include "gb/utils.hpp"

#include <cstdint>
#include <stdexcept>

namespace gb {

Cpu::Cpu()
    : pc(0x0000), sp(0x0000), a(0x00), b(0x00), c(0x00), d(0x00), e(0x00),
      f(0x00), h(0x00), l(0x00) {}

uint8_t Cpu::get_r8(Regs r) const {
  switch (r) {
  case Regs::A:
    return Cpu::a;
  case Regs::B:
    return Cpu::b;
  case Regs::C:
    return Cpu::c;
  case Regs::D:
    return Cpu::d;
  case Regs::E:
    return Cpu::e;
  case Regs::F:
    return Cpu::f;
  case Regs::H:
    return Cpu::h;
  case Regs::L:
    return Cpu::l;
  case Regs::HL: {
    uint16_t addr = Cpu::get_r16(Regs16::HL);
    return Cpu::read_ram(addr);
  }
  default:
    throw std::invalid_argument("received value different from Regs enum");
  }
}

void Cpu::set_r8(Regs r, uint8_t val) {
  switch (r) {
  case Regs::A:
    Cpu::a = val;
    break;
  case Regs::B:
    Cpu::b = val;
    break;
  case Regs::C:
    Cpu::c = val;
    break;
  case Regs::D:
    Cpu::d = val;
    break;
  case Regs::E:
    Cpu::e = val;
    break;
  case Regs::F:
    Cpu::f = val & 0xF0;
    break;
  case Regs::H:
    Cpu::h = val;
    break;
  case Regs::L:
    Cpu::l = val;
    break;
  case Regs::HL: {
    uint16_t addr = Cpu::get_r16(Regs16::HL);
    return Cpu::write_ram(addr, val);
  }
  default:
    throw std::invalid_argument("received value different from Regs enum");
  }
}

uint16_t Cpu::get_r16(Regs16 r) const {
  switch (r) {
  case Regs16::AF:
    return merge_bytes(Cpu::a, Cpu::f);
  case Regs16::BC:
    return merge_bytes(Cpu::b, Cpu::c);
  case Regs16::DE:
    return merge_bytes(Cpu::d, Cpu::e);
  case Regs16::HL:
    return merge_bytes(Cpu::h, Cpu::l);
  case Regs16::SP:
    return Cpu::sp;
  default:
    throw std::invalid_argument("received value different from Regs16 enum");
  }
}

void Cpu::set_r16(Regs16 r, uint16_t val) {
  uint8_t high = high_byte(val);
  uint8_t low = low_byte(val);

  switch (r) {
  case Regs16::AF:
    set_r8(Regs::A, high);
    set_r8(Regs::F, low);
    break;
  case Regs16::BC:
    set_r8(Regs::B, high);
    set_r8(Regs::C, low);
    break;
  case Regs16::DE:
    set_r8(Regs::D, high);
    set_r8(Regs::E, low);
    break;
  case Regs16::HL:
    set_r8(Regs::H, high);
    set_r8(Regs::L, low);
    break;
  case Regs16::SP:
    Cpu::sp = val;
    break;
  default:
    throw std::invalid_argument("received value different from Regs16 enum");
  }
}

bool Cpu::get_flag(Flags f) const {
  switch (f) {
  case Flags::Z:
    return (static_cast<int>(Cpu::f) & 0b10000000) != 0;
  case Flags::N:
    return (static_cast<int>(Cpu::f) & 0b01000000) != 0;
  case Flags::C:
    return (static_cast<int>(Cpu::f) & 0b00100000) != 0;
  case Flags::H:
    return (static_cast<int>(Cpu::f) & 0b00010000) != 0;
  default:
    throw std::invalid_argument("received value different from Flags enum");
  }
}

void Cpu::set_flag(Flags f, bool val) {
  if (val) {
    switch (f) {
    case Flags::Z:
      Cpu::f = static_cast<int>(Cpu::f) | 0b10000000;
      break;
    case Flags::N:
      Cpu::f = static_cast<int>(Cpu::f) | 0b01000000;
      break;
    case Flags::C:
      Cpu::f = static_cast<int>(Cpu::f) | 0b00100000;
      break;
    case Flags::H:
      Cpu::f = static_cast<int>(Cpu::f) | 0b00010000;
      break;
    default:
      throw std::invalid_argument("received value different from Flags enum");
    }
  } else {
    switch (f) {
    case Flags::Z:
      Cpu::f = static_cast<int>(Cpu::f) & 0b01110000;
      break;
    case Flags::N:
      Cpu::f = static_cast<int>(Cpu::f) & 0b10110000;
      break;
    case Flags::C:
      Cpu::f = static_cast<int>(Cpu::f) & 0b11010000;
      break;
    case Flags::H:
      Cpu::f = static_cast<int>(Cpu::f) & 0b11100000;
      break;
    default:
      throw std::invalid_argument("received value different from Flags enum");
    }
  }
}

uint8_t Cpu::read_ram(uint16_t addr) const { return 0; } // Todo

void Cpu::write_ram(uint16_t addr, uint8_t val) {} // Todo

uint8_t Cpu::fetch() {
  uint8_t val = read_ram(Cpu::pc);
  Cpu::pc++;
  return val;
}

uint16_t Cpu::fetch_u16() {
  uint8_t low = Cpu::fetch();
  uint8_t high = Cpu::fetch();

  uint16_t val = merge_bytes(high, low);

  return val;
}

void Cpu::dec_r16(Regs16 r) {
  const uint16_t val = Cpu::get_r16(r);
  const uint16_t dec = val - 1;
  Cpu::set_r16(r, dec);
}

void Cpu::inc_r16(Regs16 r) {
  const uint16_t val = Cpu::get_r16(r);
  const uint16_t inc = val + 1;
  Cpu::set_r16(r, inc);
}

void Cpu::dec_r8(Regs r) {
  const uint16_t val = Cpu::get_r8(r);
  const uint16_t dec = val - 1;
  const bool set_h = check_h_borrow_u8(val, 1);

  Cpu::set_r8(r, dec);
  Cpu::set_flag(Flags::N, true);
  Cpu::set_flag(Flags::Z, dec == 0);
  Cpu::set_flag(Flags::H, set_h);
}

void Cpu::inc_r8(Regs r) {
  const uint16_t val = Cpu::get_r8(r);
  const uint16_t inc = val + 1;
  const bool set_h = check_h_carry_u8(val, val);

  Cpu::set_r8(r, inc);
  Cpu::set_flag(Flags::N, false);
  Cpu::set_flag(Flags::Z, inc == 0);
  Cpu::set_flag(Flags::H, set_h);
}

} // namespace gb
