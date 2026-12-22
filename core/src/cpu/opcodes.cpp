#include "gb/cpu/opcodes.hpp"
#include "gb/cpu/mod.hpp"
#include <array>
#include <cstdint>

namespace gb {
using OpcodeHandler = std::uint8_t (*)(Cpu &);

std::uint8_t todo(Cpu &cpu) { return 1; }

std::uint8_t nop_00(Cpu &cpu) { return 1; }

std::uint8_t inc_03(Cpu &cpu) {
  cpu.inc_r16(Regs16::BC);
  return 2;
}

std::uint8_t inc_13(Cpu &cpu) {
  cpu.inc_r16(Regs16::DE);
  return 2;
}

std::uint8_t inc_23(Cpu &cpu) {
  cpu.inc_r16(Regs16::HL);
  return 2;
}

std::uint8_t inc_33(Cpu &cpu) {
  cpu.inc_r16(Regs16::SP);
  return 2;
}

std::uint8_t inc_04(Cpu &cpu) {
  cpu.inc_r8(Regs::B);
  return 1;
}

std::uint8_t inc_14(Cpu &cpu) {
  cpu.inc_r8(Regs::D);
  return 1;
}

std::uint8_t inc_24(Cpu &cpu) {
  cpu.inc_r8(Regs::H);
  return 1;
}

std::uint8_t inc_34(Cpu &cpu) {
  cpu.inc_r8(Regs::HL);
  return 3;
}

std::uint8_t dec_05(Cpu &cpu) {
  cpu.dec_r8(Regs::B);
  return 1;
}

std::uint8_t dec_15(Cpu &cpu) {
  cpu.dec_r8(Regs::D);
  return 1;
}

std::uint8_t dec_25(Cpu &cpu) {
  cpu.dec_r8(Regs::H);
  return 1;
}

std::uint8_t dec_35(Cpu &cpu) {
  cpu.dec_r8(Regs::HL);
  return 3;
}

std::uint8_t dec_0B(Cpu &cpu) {
  cpu.dec_r16(Regs16::BC);
  return 2;
}

std::uint8_t dec_1B(Cpu &cpu) {
  cpu.dec_r16(Regs16::DE);
  return 2;
}

std::uint8_t dec_2B(Cpu &cpu) {
  cpu.dec_r16(Regs16::HL);
  return 2;
}

std::uint8_t dec_3B(Cpu &cpu) {
  cpu.dec_r16(Regs16::SP);
  return 2;
}

std::uint8_t inc_0C(Cpu &cpu) {
  cpu.inc_r8(Regs::C);
  return 1;
}

std::uint8_t inc_1C(Cpu &cpu) {
  cpu.inc_r8(Regs::E);
  return 1;
}

std::uint8_t inc_2C(Cpu &cpu) {
  cpu.inc_r8(Regs::L);
  return 1;
}

std::uint8_t inc_3C(Cpu &cpu) {
  cpu.inc_r8(Regs::A);
  return 1;
}

std::uint8_t dec_0D(Cpu &cpu) {
  cpu.dec_r8(Regs::C);
  return 1;
}

std::uint8_t dec_1D(Cpu &cpu) {
  cpu.dec_r8(Regs::E);
  return 1;
}

std::uint8_t dec_2D(Cpu &cpu) {
  cpu.dec_r8(Regs::L);
  return 1;
}

std::uint8_t dec_3D(Cpu &cpu) {
  cpu.dec_r8(Regs::A);
  return 1;
}

const std::array<OpcodeHandler, 256> OPCODES = {
    nop_00, todo, todo, inc_03, inc_04, dec_05, todo, todo,
    todo,   todo, todo, dec_0B, inc_0C, dec_0D, todo, todo, // 0x00
    todo,   todo, todo, inc_13, inc_14, dec_15, todo, todo,
    todo,   todo, todo, dec_1B, inc_1C, dec_1D, todo, todo, // 0x10
    todo,   todo, todo, inc_23, inc_24, dec_25, todo, todo,
    todo,   todo, todo, dec_2B, inc_2C, dec_2D, todo, todo, // 0x20
    todo,   todo, todo, inc_33, inc_34, dec_35, todo, todo,
    todo,   todo, todo, dec_3B, inc_3C, dec_3D, todo, todo, // 0x30
    todo,   todo, todo, todo,   todo,   todo,   todo, todo,
    todo,   todo, todo, todo,   todo,   todo,   todo, todo, // 0x40
    todo,   todo, todo, todo,   todo,   todo,   todo, todo,
    todo,   todo, todo, todo,   todo,   todo,   todo, todo, // 0x50
    todo,   todo, todo, todo,   todo,   todo,   todo, todo,
    todo,   todo, todo, todo,   todo,   todo,   todo, todo, // 0x60
    todo,   todo, todo, todo,   todo,   todo,   todo, todo,
    todo,   todo, todo, todo,   todo,   todo,   todo, todo, // 0x70
    todo,   todo, todo, todo,   todo,   todo,   todo, todo,
    todo,   todo, todo, todo,   todo,   todo,   todo, todo, // 0x80
    todo,   todo, todo, todo,   todo,   todo,   todo, todo,
    todo,   todo, todo, todo,   todo,   todo,   todo, todo, // 0x90
    todo,   todo, todo, todo,   todo,   todo,   todo, todo,
    todo,   todo, todo, todo,   todo,   todo,   todo, todo, // 0xA0
    todo,   todo, todo, todo,   todo,   todo,   todo, todo,
    todo,   todo, todo, todo,   todo,   todo,   todo, todo, // 0xB0
    todo,   todo, todo, todo,   todo,   todo,   todo, todo,
    todo,   todo, todo, todo,   todo,   todo,   todo, todo, // 0xC0
    todo,   todo, todo, todo,   todo,   todo,   todo, todo,
    todo,   todo, todo, todo,   todo,   todo,   todo, todo, // 0xD0
    todo,   todo, todo, todo,   todo,   todo,   todo, todo,
    todo,   todo, todo, todo,   todo,   todo,   todo, todo, // 0xE0
    todo,   todo, todo, todo,   todo,   todo,   todo, todo,
    todo,   todo, todo, todo,   todo,   todo,   todo, todo, // 0xF0
};

uint8_t execute(Cpu &cpu) {
  uint8_t op_index = cpu.fetch();

  return 0; // Todo
}

} // namespace gb
