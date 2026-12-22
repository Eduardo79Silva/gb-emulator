#include "gb/cpu/opcodes.hpp"
#include <array>
#include <cstdint>

namespace gb {
using OpcodeHandler = std::uint8_t (*)(Cpu &);

std::uint8_t todo(Cpu &cpu) { return 1; }

std::uint8_t nop_00(Cpu &cpu) { return 1; }

const std::array<OpcodeHandler, 256> OPCODES = {
    nop_00, todo, todo, todo, todo, todo, todo, todo,
    todo,   todo, todo, todo, todo, todo, todo, todo, // 0x00
    todo,   todo, todo, todo, todo, todo, todo, todo,
    todo,   todo, todo, todo, todo, todo, todo, todo, // 0x10
    todo,   todo, todo, todo, todo, todo, todo, todo,
    todo,   todo, todo, todo, todo, todo, todo, todo, // 0x20
    todo,   todo, todo, todo, todo, todo, todo, todo,
    todo,   todo, todo, todo, todo, todo, todo, todo, // 0x30
    todo,   todo, todo, todo, todo, todo, todo, todo,
    todo,   todo, todo, todo, todo, todo, todo, todo, // 0x40
    todo,   todo, todo, todo, todo, todo, todo, todo,
    todo,   todo, todo, todo, todo, todo, todo, todo, // 0x50
    todo,   todo, todo, todo, todo, todo, todo, todo,
    todo,   todo, todo, todo, todo, todo, todo, todo, // 0x60
    todo,   todo, todo, todo, todo, todo, todo, todo,
    todo,   todo, todo, todo, todo, todo, todo, todo, // 0x70
    todo,   todo, todo, todo, todo, todo, todo, todo,
    todo,   todo, todo, todo, todo, todo, todo, todo, // 0x80
    todo,   todo, todo, todo, todo, todo, todo, todo,
    todo,   todo, todo, todo, todo, todo, todo, todo, // 0x90
    todo,   todo, todo, todo, todo, todo, todo, todo,
    todo,   todo, todo, todo, todo, todo, todo, todo, // 0xA0
    todo,   todo, todo, todo, todo, todo, todo, todo,
    todo,   todo, todo, todo, todo, todo, todo, todo, // 0xB0
    todo,   todo, todo, todo, todo, todo, todo, todo,
    todo,   todo, todo, todo, todo, todo, todo, todo, // 0xC0
    todo,   todo, todo, todo, todo, todo, todo, todo,
    todo,   todo, todo, todo, todo, todo, todo, todo, // 0xD0
    todo,   todo, todo, todo, todo, todo, todo, todo,
    todo,   todo, todo, todo, todo, todo, todo, todo, // 0xE0
    todo,   todo, todo, todo, todo, todo, todo, todo,
    todo,   todo, todo, todo, todo, todo, todo, todo, // 0xF0
};

uint8_t execute(Cpu &cpu) {
  uint8_t op_index = cpu.fetch();

  return 0; // Todo
}

} // namespace gb
