#pragma once

#include "mos6502/instruction_table.hpp"
#include "mos6502/mos6502.hpp"

namespace simpsys::mos6502::instructions {

uint8_t instruction_DEC(CMos6502& mos6502, const Instruction& instruction, const std::vector<uint8_t>& bytes) {
    const auto address = address::resolve(mos6502, instruction, bytes);
    const uint8_t data = mos6502.Read(address.value) - 1;

    mos6502.Write(address.value, data);

    set_n(mos6502, (data & 0b10000000) != 0);
    set_z(mos6502, data == 0);

    // even though this instruction supports addressing modes requiring +1 cycle on page cross for other instructions,
    // there seem to be no additional cycles neccessary for DEC
    return 0;
}

uint8_t instruction_DEX(CMos6502& mos6502, const Instruction& instruction, const std::vector<uint8_t>& bytes) {
    mos6502[X] -= 1;
    set_n(mos6502, (mos6502[X] & 0b10000000) != 0);
    set_z(mos6502, mos6502[X] == 0);
    return 0;
}

uint8_t instruction_DEY(CMos6502& mos6502, const Instruction& instruction, const std::vector<uint8_t>& bytes) {
    mos6502[Y] -= 1;
    set_n(mos6502, (mos6502[Y] & 0b10000000) != 0);
    set_z(mos6502, mos6502[Y] == 0);
    return 0;
}

uint8_t instruction_INC(CMos6502& mos6502, const Instruction& instruction, const std::vector<uint8_t>& bytes) {
    const auto address = address::resolve(mos6502, instruction, bytes);
    const uint8_t data = mos6502.Read(address.value) + 1;
    mos6502.Write(address.value, data);

    set_n(mos6502, (data & 0b10000000) != 0);
    set_z(mos6502, data == 0);

    // even though this instruction supports addressing modes requiring +1 cycle on page cross for other instructions,
    // there seem to be no additional cycles neccessary for DEC
    return 0;
}

uint8_t instruction_INX(CMos6502& mos6502, const Instruction& instruction, const std::vector<uint8_t>& bytes) {
    mos6502[X] += 1;
    set_n(mos6502, (mos6502[X] & 0b10000000) != 0);
    set_z(mos6502, mos6502[X] == 0);
    return 0;
}

uint8_t instruction_INY(CMos6502& mos6502, const Instruction& instruction, const std::vector<uint8_t>& bytes) {
    mos6502[Y] += 1;
    set_n(mos6502, (mos6502[Y] & 0b10000000) != 0);
    set_z(mos6502, mos6502[Y] == 0);
    return 0;
}

constexpr void get_increment_instructions(std::array<simpsys::mos6502::Instruction, 256>& table) {
    table[0xEE] = { instruction_INC, InstructionAddressingMode::Absolute,         3, 6 };
    table[0xFE] = { instruction_INC, InstructionAddressingMode::AbsoluteIndexedX, 3, 7 };
    table[0xE6] = { instruction_INC, InstructionAddressingMode::ZeroPage,         2, 5 };
    table[0xE6] = { instruction_INC, InstructionAddressingMode::ZeroPageIndexedX, 2, 6 };

    table[0xE8] = { instruction_INX, InstructionAddressingMode::Implied,          1, 2 };
    table[0xC8] = { instruction_INY, InstructionAddressingMode::Implied,          1, 2 };

    table[0xCE] = { instruction_DEC, InstructionAddressingMode::Absolute,         3, 6 };
    table[0xDE] = { instruction_DEC, InstructionAddressingMode::AbsoluteIndexedX, 3, 7 };
    table[0xC6] = { instruction_DEC, InstructionAddressingMode::ZeroPage,         2, 5 };
    table[0xD6] = { instruction_DEC, InstructionAddressingMode::ZeroPageIndexedX, 2, 6 };

    table[0xCA] = { instruction_DEX, InstructionAddressingMode::Implied,          1, 2 };
    table[0x88] = { instruction_DEY, InstructionAddressingMode::Implied,          1, 2 };
}

}
