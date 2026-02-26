#pragma once

#include "mos6502/instruction_table.hpp"
#include "mos6502/mos6502.hpp"

namespace simpsys::mos6502::instructions {

uint8_t instruction_TAX(CMos6502& mos6502, const Instruction& instruction, const std::vector<uint8_t>& bytes) {
    mos6502.X() = mos6502.A();
    set_n(mos6502);
    set_z(mos6502);
}

uint8_t instruction_TAY(CMos6502& mos6502, const Instruction& instruction, const std::vector<uint8_t>& bytes) {
    mos6502.Y() = mos6502.A();
    set_n(mos6502);
    set_z(mos6502);
}

uint8_t instruction_TSX(CMos6502& mos6502, const Instruction& instruction, const std::vector<uint8_t>& bytes) {
    mos6502.X() = mos6502.StackPointer();
    set_n(mos6502, mos6502.X() & 0x80 != 0);
    set_z(mos6502, mos6502.X() == 0);
}

uint8_t instruction_TXA(CMos6502& mos6502, const Instruction& instruction, const std::vector<uint8_t>& bytes) {
    mos6502.A() = mos6502.X();
    set_n(mos6502);
    set_z(mos6502);
}

uint8_t instruction_TXS(CMos6502& mos6502, const Instruction& instruction, const std::vector<uint8_t>& bytes) {
    mos6502.StackPointer() = mos6502.X();
    set_n(mos6502, mos6502.StackPointer() & 0x0080 != 0);
    set_z(mos6502, mos6502.StackPointer() == 0);
}

uint8_t instruction_TYA(CMos6502& mos6502, const Instruction& instruction, const std::vector<uint8_t>& bytes) {
    mos6502.A() = mos6502.Y();
    set_n(mos6502);
    set_z(mos6502);
}

constexpr void get_transfer_instructions(std::array<simpsys::mos6502::Instruction, 256>& table) {
    table[0xAA] = { instruction_TAX, InstructionAddressingMode::Implied, 1, 2 };
    table[0xA8] = { instruction_TAY, InstructionAddressingMode::Implied, 1, 2 };
    table[0xBA] = { instruction_TSX, InstructionAddressingMode::Implied, 1, 2 };
    table[0x8A] = { instruction_TXA, InstructionAddressingMode::Implied, 1, 2 };
    table[0x9A] = { instruction_TXS, InstructionAddressingMode::Implied, 1, 2 };
    table[0x98] = { instruction_TYA, InstructionAddressingMode::Implied, 1, 2 };
}

}
