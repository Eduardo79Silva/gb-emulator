#include "gb/cpu/opcodes.hpp"
#include "gb/cpu/mod.hpp"
#include <array>
#include <cstdint>

namespace gb {
using OpcodeHandler = std::uint8_t (*)(Cpu &);

std::uint8_t todo(Cpu &cpu) { return 1; }

std::uint8_t nop_00(Cpu &cpu) { return 1; }

std::uint8_t ld_01(Cpu &cpu) {
  std::uint16_t val = cpu.fetch_u16();
  cpu.set_r16(Regs16::BC, val);

  return 3;
}

std::uint8_t ld_11(Cpu &cpu) {
  std::uint16_t val = cpu.fetch_u16();
  cpu.set_r16(Regs16::DE, val);

  return 3;
}

std::uint8_t ld_21(Cpu &cpu) {
  std::uint16_t val = cpu.fetch_u16();
  cpu.set_r16(Regs16::HL, val);

  return 3;
}

std::uint8_t ld_31(Cpu &cpu) {
  std::uint16_t val = cpu.fetch_u16();
  cpu.set_r16(Regs16::SP, val);

  return 3;
}

std::uint8_t ld_08(Cpu &cpu) {
  std::uint16_t addr = cpu.fetch_u16();
  std::uint16_t val = cpu.get_r16(Regs16::SP);
  cpu.write_ram(addr, static_cast<std::uint8_t>(val & 0xFF));
  cpu.write_ram(addr + 1, static_cast<std::uint8_t>((val >> 8) & 0xFF));

  return 5;
}

uint8_t ld_2a(Cpu &cpu) {
  uint16_t addr = cpu.get_r16(Regs16::HL);
  uint16_t val = cpu.read_ram(addr);
  cpu.set_r8(Regs::A, val);
  cpu.set_r16(Regs16::HL, addr + 1);
  return 2;
}

std::uint8_t ld_02(Cpu &cpu) {
  std::uint16_t addr = cpu.get_r16(Regs16::BC);
  std::uint8_t val = cpu.get_r8(Regs::A);
  cpu.write_ram(addr, val);

  return 2;
}

std::uint8_t ld_12(Cpu &cpu) {
  std::uint16_t addr = cpu.get_r16(Regs16::DE);
  std::uint8_t val = cpu.get_r8(Regs::A);
  cpu.write_ram(addr, val);

  return 2;
}

std::uint8_t ld_22(Cpu &cpu) {
  std::uint16_t addr = cpu.get_r16(Regs16::HL);
  std::uint8_t val = cpu.get_r8(Regs::A);
  cpu.write_ram(addr, val);
  cpu.set_r16(Regs16::HL, addr + 1);

  return 2;
}

std::uint8_t ld_32(Cpu &cpu) {
  std::uint16_t addr = cpu.get_r16(Regs16::HL);
  std::uint8_t val = cpu.get_r8(Regs::A);
  cpu.write_ram(addr, val);
  cpu.set_r16(Regs16::HL, addr - 1);

  return 2;
}

std::uint8_t ld_0A(Cpu &cpu) {
  std::uint16_t addr = cpu.get_r16(Regs16::BC);
  std::uint8_t val = cpu.read_ram(addr);
  cpu.set_r8(Regs::A, val);

  return 2;
}

std::uint8_t ld_1A(Cpu &cpu) {
  std::uint16_t addr = cpu.get_r16(Regs16::DE);
  std::uint8_t val = cpu.read_ram(addr);
  cpu.set_r8(Regs::A, val);

  return 2;
}

std::uint8_t ld_3A(Cpu &cpu) {
  std::uint16_t addr = cpu.get_r16(Regs16::HL);
  std::uint8_t val = cpu.read_ram(addr);
  cpu.set_r8(Regs::A, val);
  cpu.set_r16(Regs16::HL, addr - 1);

  return 2;
}

std::uint8_t ld_06(Cpu &cpu) {
  std::uint8_t val = cpu.fetch();
  cpu.set_r8(Regs::B, val);

  return 2;
}

std::uint8_t ld_0E(Cpu &cpu) {
  std::uint8_t val = cpu.fetch();
  cpu.set_r8(Regs::C, val);

  return 2;
}

std::uint8_t ld_16(Cpu &cpu) {
  std::uint8_t val = cpu.fetch();
  cpu.set_r8(Regs::D, val);

  return 2;
}

std::uint8_t ld_1E(Cpu &cpu) {
  std::uint8_t val = cpu.fetch();
  cpu.set_r8(Regs::E, val);

  return 2;
}

std::uint8_t ld_26(Cpu &cpu) {
  std::uint8_t val = cpu.fetch();
  cpu.set_r8(Regs::H, val);

  return 2;
}

std::uint8_t ld_2E(Cpu &cpu) {
  std::uint8_t val = cpu.fetch();
  cpu.set_r8(Regs::L, val);

  return 2;
}

std::uint8_t ld_36(Cpu &cpu) {
  std::uint8_t val = cpu.fetch();
  cpu.set_r8(Regs::HL, val);

  return 3;
}

std::uint8_t ld_3E(Cpu &cpu) {
  std::uint8_t val = cpu.fetch();
  cpu.set_r8(Regs::A, val);

  return 2;
}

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

std::uint8_t ld_40(Cpu &cpu) { return 1; }

std::uint8_t ld_41(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::C);
  cpu.set_r8(Regs::B, val);

  return 1;
}

std::uint8_t ld_42(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::D);
  cpu.set_r8(Regs::B, val);

  return 1;
}

std::uint8_t ld_43(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::E);
  cpu.set_r8(Regs::B, val);

  return 1;
}

std::uint8_t ld_44(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::H);
  cpu.set_r8(Regs::B, val);

  return 1;
}

std::uint8_t ld_45(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::L);
  cpu.set_r8(Regs::B, val);

  return 1;
}

std::uint8_t ld_46(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::HL);
  cpu.set_r8(Regs::B, val);

  return 2;
}

std::uint8_t ld_47(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::A);
  cpu.set_r8(Regs::B, val);

  return 1;
}

std::uint8_t ld_48(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::B);
  cpu.set_r8(Regs::C, val);
  return 1;
}

std::uint8_t ld_49(Cpu &cpu) { return 1; }

std::uint8_t ld_4A(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::D);
  cpu.set_r8(Regs::C, val);

  return 1;
}

std::uint8_t ld_4B(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::E);
  cpu.set_r8(Regs::C, val);

  return 1;
}

std::uint8_t ld_4C(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::H);
  cpu.set_r8(Regs::C, val);

  return 1;
}

std::uint8_t ld_4D(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::L);
  cpu.set_r8(Regs::C, val);

  return 1;
}

std::uint8_t ld_4E(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::HL);
  cpu.set_r8(Regs::C, val);

  return 2;
}

std::uint8_t ld_4F(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::A);
  cpu.set_r8(Regs::C, val);

  return 1;
}

std::uint8_t ld_50(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::B);
  cpu.set_r8(Regs::D, val);

  return 1;
}

std::uint8_t ld_51(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::C);
  cpu.set_r8(Regs::D, val);

  return 1;
}

std::uint8_t ld_52(Cpu &cpu) { return 1; }

std::uint8_t ld_53(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::E);
  cpu.set_r8(Regs::D, val);

  return 1;
}

std::uint8_t ld_54(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::H);
  cpu.set_r8(Regs::D, val);

  return 1;
}

std::uint8_t ld_55(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::L);
  cpu.set_r8(Regs::D, val);

  return 1;
}

std::uint8_t ld_56(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::HL);
  cpu.set_r8(Regs::D, val);

  return 2;
}

std::uint8_t ld_57(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::A);
  cpu.set_r8(Regs::D, val);

  return 1;
}

std::uint8_t ld_58(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::B);
  cpu.set_r8(Regs::E, val);
  return 1;
}

std::uint8_t ld_59(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::C);
  cpu.set_r8(Regs::E, val);
  return 1;
}

std::uint8_t ld_5A(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::D);
  cpu.set_r8(Regs::E, val);

  return 1;
}

std::uint8_t ld_5B(Cpu &cpu) { return 1; }

std::uint8_t ld_5C(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::H);
  cpu.set_r8(Regs::E, val);

  return 1;
}

std::uint8_t ld_5D(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::L);
  cpu.set_r8(Regs::E, val);

  return 1;
}

std::uint8_t ld_5E(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::HL);
  cpu.set_r8(Regs::E, val);

  return 2;
}

std::uint8_t ld_5F(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::A);
  cpu.set_r8(Regs::E, val);

  return 1;
}

std::uint8_t ld_60(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::B);
  cpu.set_r8(Regs::H, val);

  return 1;
}

std::uint8_t ld_61(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::C);
  cpu.set_r8(Regs::H, val);

  return 1;
}

std::uint8_t ld_62(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::D);
  cpu.set_r8(Regs::H, val);

  return 1;
}

std::uint8_t ld_63(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::E);
  cpu.set_r8(Regs::H, val);

  return 1;
}

std::uint8_t ld_64(Cpu &cpu) { return 1; }

std::uint8_t ld_65(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::L);
  cpu.set_r8(Regs::H, val);

  return 1;
}

std::uint8_t ld_66(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::HL);
  cpu.set_r8(Regs::H, val);

  return 2;
}

std::uint8_t ld_67(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::A);
  cpu.set_r8(Regs::H, val);

  return 1;
}

std::uint8_t ld_68(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::B);
  cpu.set_r8(Regs::L, val);
  return 1;
}

std::uint8_t ld_69(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::C);
  cpu.set_r8(Regs::L, val);
  return 1;
}

std::uint8_t ld_6A(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::D);
  cpu.set_r8(Regs::L, val);

  return 1;
}

std::uint8_t ld_6B(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::E);
  cpu.set_r8(Regs::L, val);

  return 1;
}

std::uint8_t ld_6C(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::H);
  cpu.set_r8(Regs::L, val);

  return 1;
}

std::uint8_t ld_6D(Cpu &cpu) { return 1; }

std::uint8_t ld_6E(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::HL);
  cpu.set_r8(Regs::L, val);

  return 2;
}

std::uint8_t ld_6F(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::A);
  cpu.set_r8(Regs::L, val);

  return 1;
}

std::uint8_t ld_70(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::B);
  cpu.set_r8(Regs::HL, val);

  return 2;
}

std::uint8_t ld_71(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::C);
  cpu.set_r8(Regs::HL, val);

  return 2;
}

std::uint8_t ld_72(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::D);
  cpu.set_r8(Regs::HL, val);

  return 2;
}

std::uint8_t ld_73(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::E);
  cpu.set_r8(Regs::HL, val);

  return 2;
}

std::uint8_t ld_74(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::H);
  cpu.set_r8(Regs::HL, val);

  return 2;
}

std::uint8_t ld_75(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::L);
  cpu.set_r8(Regs::HL, val);

  return 2;
}

// std::uint8_t ld_76(Cpu &cpu) {
//   std::uint8_t val = cpu.get_r8(Regs::HL);
//   cpu.set_r8(Regs::HL, val);
//
//   return 2;
// }

std::uint8_t ld_77(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::A);
  cpu.set_r8(Regs::HL, val);

  return 2;
}

std::uint8_t ld_78(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::B);
  cpu.set_r8(Regs::A, val);
  return 1;
}

std::uint8_t ld_79(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::C);
  cpu.set_r8(Regs::A, val);
  return 1;
}

std::uint8_t ld_7A(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::D);
  cpu.set_r8(Regs::A, val);

  return 1;
}

std::uint8_t ld_7B(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::E);
  cpu.set_r8(Regs::A, val);

  return 1;
}

std::uint8_t ld_7C(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::H);
  cpu.set_r8(Regs::A, val);

  return 1;
}

std::uint8_t ld_7D(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::L);
  cpu.set_r8(Regs::A, val);

  return 1;
}

std::uint8_t ld_7E(Cpu &cpu) {
  std::uint8_t val = cpu.get_r8(Regs::HL);
  cpu.set_r8(Regs::A, val);

  return 2;
}

std::uint8_t ld_7F(Cpu &cpu) { return 1; }

std::uint8_t ld_E0(Cpu &cpu) {
  std::uint16_t offset = static_cast<std::uint16_t>(cpu.fetch());
  std::uint16_t addr = 0xFF00 + offset;
  std::uint8_t val = cpu.get_r8(Regs::A);
  cpu.write_ram(addr, val);
  return 3;
}

std::uint8_t ld_E2(Cpu &cpu) {
  std::uint16_t offset = static_cast<std::uint16_t>(cpu.get_r8(Regs::C));
  std::uint16_t addr = 0xFF00 + offset;
  std::uint8_t val = cpu.get_r8(Regs::A);
  cpu.write_ram(addr, val);

  return 2;
}

std::uint8_t ld_EA(Cpu &cpu) {
  std::uint16_t addr = cpu.fetch_u16();
  std::uint8_t val = cpu.get_r8(Regs::A);
  cpu.write_ram(addr, val);

  return 4;
}

std::uint8_t ld_F0(Cpu &cpu) {
  std::uint16_t offset = static_cast<std::uint16_t>(cpu.fetch());
  std::uint16_t addr = 0xFF00 + offset;
  std::uint8_t val = cpu.read_ram(addr);
  cpu.set_r8(Regs::A, val);

  return 3;
}

std::uint8_t ld_F2(Cpu &cpu) {
  std::uint16_t offset = static_cast<std::uint16_t>(cpu.get_r8(Regs::C));
  std::uint16_t addr = 0xFF00 + offset;
  std::uint8_t val = cpu.read_ram(addr);
  cpu.set_r8(Regs::A, val);

  return 2;
}

std::uint8_t ld_F8(Cpu &cpu) {
  std::uint8_t byte = cpu.fetch();
  std::uint16_t sp = cpu.get_r16(Regs16::SP);
  std::uint16_t val = sp + static_cast<std::int8_t>(byte);
  cpu.set_r16(Regs16::HL, val);

  cpu.set_flag(Flags::Z, false);
  cpu.set_flag(Flags::N, false);
  cpu.set_flag(Flags::H, (sp & 0x0F) + (byte & 0x0F) > 0x0F);
  cpu.set_flag(Flags::C, (sp & 0xFF) + byte > 0xFF);

  return 3;
}

std::uint8_t ld_F9(Cpu &cpu) {
  std::uint16_t val = cpu.get_r16(Regs16::HL);
  cpu.set_r16(Regs16::SP, val);

  return 2;
}

std::uint8_t ld_FA(Cpu &cpu) {
  std::uint16_t addr = cpu.fetch_u16();
  std::uint8_t val = cpu.read_ram(addr);
  cpu.set_r8(Regs::A, val);

  return 4;
}

// clang-format off
const std::array<OpcodeHandler, 256> OPCODES = {
//  x0      x1      x2      x3      x4      x5      x6      x7      x8      x9      xA      xB      xC      xD      xE      xF
    nop_00, ld_01,  ld_02,  inc_03, inc_04, dec_05, ld_06,  todo,   ld_08,  todo,   ld_0A,  dec_0B, inc_0C, dec_0D, ld_0E,  todo,   // 0x
    todo,   ld_11,  ld_12,  inc_13, inc_14, dec_15, ld_16,  todo,   todo,   todo,   ld_1A,  dec_1B, inc_1C, dec_1D, ld_1E,  todo,   // 1x
    todo,   ld_21,  ld_22,  inc_23, inc_24, dec_25, ld_26,  todo,   todo,   todo,   ld_2a,  dec_2B, inc_2C, dec_2D, ld_2E,  todo,   // 2x
    todo,   ld_31,  ld_32,  inc_33, inc_34, dec_35, ld_36,  todo,   todo,   todo,   ld_3A,  dec_3B, inc_3C, dec_3D, ld_3E,  todo,   // 3x
    ld_40,  ld_41,  ld_42,  ld_43,  ld_44,  ld_45,  ld_46,  ld_47,  ld_48,  ld_49,  ld_4A,  ld_4B,  ld_4C,  ld_4D,  ld_4E,  ld_4F,  // 4x
    ld_50,  ld_51,  ld_52,  ld_53,  ld_54,  ld_55,  ld_56,  ld_57,  ld_58,  ld_59,  ld_5A,  ld_5B,  ld_5C,  ld_5D,  ld_5E,  ld_5F,  // 5x
    ld_60,  ld_61,  ld_62,  ld_63,  ld_64,  ld_65,  ld_66,  ld_67,  ld_68,  ld_69,  ld_6A,  ld_6B,  ld_6C,  ld_6D,  ld_6E,  ld_6F,  // 6x
    ld_70,  ld_71,  ld_72,  ld_73,  ld_74,  ld_75,  todo,   ld_77,  ld_78,  ld_79,  ld_7A,  ld_7B,  ld_7C,  ld_7D,  ld_7E,  ld_7F,  // 7x
    todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   // 8x
    todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   // 9x
    todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   // Ax
    todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   // Bx
    todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   // Cx
    todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   todo,   // Dx
    ld_E0,  todo,   ld_E2,  todo,   todo,   todo,   todo,   todo,   todo,   todo,   ld_EA,  todo,   todo,   todo,   todo,   todo,   // Ex
    ld_F0,  todo,   ld_F2,  todo,   todo,   todo,   todo,   todo,   ld_F8,  ld_F9,  ld_FA,  todo,   todo,   todo,   todo,   todo,   // Fx
};
// clang-format on

std::uint8_t execute(Cpu &cpu) {
  std::uint8_t op_index = cpu.fetch();

  return 0; // Todo
}

} // namespace gb
