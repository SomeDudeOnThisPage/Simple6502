#pragma once

#include "mos6502/instruction_table.hpp"
#include "mos6502/mos6502.hpp"

namespace simpsys::mos6502::instructions {

/**
 * @brief The shift left instruction shifts either the accumulator or the address memory location 1 bit to the left, with the bit 0 always being set to 0 and the input bit 7 being stored in the carry flag. ASL either shifts the accumulator left 1 bit or is a read/modify/write instruction that affects only memory.
 *
 * @param mos6502
 * @param instruction
 * @param bytes
 * @return uint8_t Additional cycles.
 */
uint8_t instruction_ASL(CMos6502& mos6502, const Instruction& instruction, const std::vector<uint8_t>& bytes) {
    if (instruction.mode == InstructionAddressingMode::Accumulator) {
        simpsys::mos6502::set_c(mos6502, mos6502.A() & 0b10000000);
        simpsys::mos6502::set_n(mos6502, mos6502.A() & 0b01000000);
        mos6502.A() <<= 1;
        simpsys::mos6502::set_z(mos6502);
        return false;
    }

    const auto address = address::resolve(mos6502, instruction, bytes);
    auto data = mos6502.Read(address.value);
    simpsys::mos6502::set_c(mos6502, data & 0b10000000);
    simpsys::mos6502::set_n(mos6502, data & 0b01000000);
    data <<= 1;
    simpsys::mos6502::set_z(mos6502, data == 0);
    mos6502.Write(address.value, data);
    return address.increment_cycles;
}

/**
 * @brief The shift left instruction shifts either the accumulator or the address memory location 1 bit to the left, with the bit 0 always being set to 0 and the input bit 7 being stored in the carry flag. ASL either shifts the accumulator left 1 bit or is a read/modify/write instruction that affects only memory.
 *
 * @param mos6502
 * @param instruction
 * @param bytes
 * @return uint8_t Additional cycles.
 */
uint8_t instruction_LSR(CMos6502& mos6502, const Instruction& instruction, const std::vector<uint8_t>& bytes) {
    if (instruction.mode == InstructionAddressingMode::Accumulator) {
        simpsys::mos6502::set_c(mos6502, mos6502.A() & 0b00000001);
        simpsys::mos6502::set_n(mos6502, false);
        mos6502.A() >>= 1;
        simpsys::mos6502::set_z(mos6502);
        return false;
    }

    const auto address = address::resolve(mos6502, instruction, bytes);
    auto data = mos6502.Read(address.value);
    simpsys::mos6502::set_c(mos6502, data & 0b00000001);
    simpsys::mos6502::set_n(mos6502, false);
    data >>= 1;
    simpsys::mos6502::set_z(mos6502, data == 0);
    mos6502.Write(address.value, data);
    return address.increment_cycles;
}

uint8_t instruction_ROL(CMos6502& mos6502, const Instruction& instruction, const std::vector<uint8_t>& bytes) {
    if (instruction.mode == InstructionAddressingMode::Accumulator) {
        const bool c = mos6502.A() & 0b10000000;
        mos6502.A() <<= 1;
        if (mos6502.Flags() & Flags::C) {
            mos6502.A() |= 0b00000001;
        }

        simpsys::mos6502::set_c(mos6502, c);
        simpsys::mos6502::set_n(mos6502);
        simpsys::mos6502::set_z(mos6502);
        return false;
    }

    const auto address = address::resolve(mos6502, instruction, bytes);
    auto data = mos6502.Read(address.value);
    const bool c = data & 0b10000000;

    data <<= 1;
    if (mos6502.Flags() & Flags::C) {
        data |= 0b00000001;
    }

    simpsys::mos6502::set_c(mos6502, c);
    simpsys::mos6502::set_n(mos6502);
    simpsys::mos6502::set_z(mos6502);

    mos6502.Write(address.value, data);
    return address.increment_cycles;
}

uint8_t instruction_ROR(CMos6502& mos6502, const Instruction& instruction, const std::vector<uint8_t>& bytes) {
    if (instruction.mode == InstructionAddressingMode::Accumulator) {
        const bool c = mos6502.A() & 0b00000001;
        mos6502.A() >>= 1;
        if (mos6502.Flags() & Flags::C) {
            mos6502.A() |= 0b10000000;
        }

        simpsys::mos6502::set_c(mos6502, c);
        simpsys::mos6502::set_n(mos6502);
        simpsys::mos6502::set_z(mos6502);
        return false;
    }

    const auto address = address::resolve(mos6502, instruction, bytes);
    auto data = mos6502.Read(address.value);
    const bool c = data & 0b00000001;

    data >>= 1;
    if (mos6502.Flags() & Flags::C) {
        data |= 0b10000000;
    }

    simpsys::mos6502::set_c(mos6502, c);
    simpsys::mos6502::set_n(mos6502);
    simpsys::mos6502::set_z(mos6502);

    mos6502.Write(address.value, data);
    return address.increment_cycles;
}

constexpr void get_shift_instructions(std::array<simpsys::mos6502::Instruction, 256>& table) {
    table[0x0A] = { instruction_ASL, InstructionAddressingMode::Accumulator,        1, 2 };
    table[0x0E] = { instruction_ASL, InstructionAddressingMode::Absolute,           3, 6 };
    table[0x1E] = { instruction_ASL, InstructionAddressingMode::AbsoluteIndexedX,   3, 7 };
    table[0x06] = { instruction_ASL, InstructionAddressingMode::ZeroPage,           2, 5 };
    table[0x16] = { instruction_ASL, InstructionAddressingMode::ZeroPageIndexedX,   2, 6 };

    table[0x4A] = { instruction_LSR, InstructionAddressingMode::Accumulator,        1, 2 };
    table[0x4E] = { instruction_LSR, InstructionAddressingMode::Absolute,           3, 6 };
    table[0x5E] = { instruction_LSR, InstructionAddressingMode::AbsoluteIndexedX,   3, 7 };
    table[0x46] = { instruction_LSR, InstructionAddressingMode::ZeroPage,           2, 5 };
    table[0x56] = { instruction_LSR, InstructionAddressingMode::ZeroPageIndexedX,   2, 6 };

    table[0x2A] = { instruction_ROL, InstructionAddressingMode::Accumulator,        1, 2 };
    table[0x2E] = { instruction_ROL, InstructionAddressingMode::Absolute,           3, 6 };
    table[0x3E] = { instruction_ROL, InstructionAddressingMode::AbsoluteIndexedX,   3, 7 };
    table[0x26] = { instruction_ROL, InstructionAddressingMode::ZeroPage,           2, 5 };
    table[0x36] = { instruction_ROL, InstructionAddressingMode::ZeroPageIndexedX,   2, 6 };

    table[0x6A] = { instruction_ROR, InstructionAddressingMode::Accumulator,        1, 2 };
    table[0x6E] = { instruction_ROR, InstructionAddressingMode::Absolute,           3, 6 };
    table[0x7E] = { instruction_ROR, InstructionAddressingMode::AbsoluteIndexedX,   3, 7 };
    table[0x66] = { instruction_ROR, InstructionAddressingMode::ZeroPage,           2, 5 };
    table[0x76] = { instruction_ROR, InstructionAddressingMode::ZeroPageIndexedX,   2, 6 };
}

}
