#pragma once

#include "mos6502/instruction_table.hpp"
#include "mos6502/mos6502.hpp"

namespace simpsys::mos6502::instructions {

/**
 * @brief The AND instruction transfer the accumulator and memory to the adder which performs a bit-by-bit AND operation and stores the result back in the accumulator.
 *
 * @param mos6502
 * @param instruction
 * @param bytes
 * @param size
 * @return uint8_t Additional cycles.
 */
uint8_t instruction_AND(CMos6502& mos6502, const Instruction& instruction, const std::vector<uint8_t>& bytes) {
    bool increment_cycles = false;

    if (instruction.mode == InstructionAddressingMode::Immediate) {
        mos6502.A() &= bytes[1];
    } else {
        const auto address = address::resolve(mos6502, instruction, bytes);
        mos6502.A() &= mos6502.Read(address.value);
        increment_cycles = address.increment_cycles;
    }

    simpsys::mos6502::set_n(mos6502);
    simpsys::mos6502::set_z(mos6502);
    return increment_cycles;
}

/**
 * @brief This instruction performs an AND between a memory location and the accumulator but does not store the result of the AND into the accumulator.
 *
 * @param mos6502
 * @param instruction
 * @param bytes
 * @return uint8_t Additional cycles.
 */
uint8_t instruction_BIT(CMos6502& mos6502, const Instruction& instruction, const std::vector<uint8_t>& bytes) {
    const auto address = address::resolve(mos6502, instruction, bytes);
    const uint8_t data = mos6502.Read(address.value);

    set_n(mos6502, data & 0b10000000);
    set_v(mos6502, data & 0b01000000); // wtf
    set_z(mos6502, (data & mos6502.A()) == 0);

    return address.increment_cycles;
}

/**
 * @brief The EOR instruction transfers the memory and the accumulator to the adder which performs a binary "EXCLUSIVE OR" on a bit-by-bit basis and stores the result in the accumulator.
 *
 * @param mos6502
 * @param instruction
 * @param bytes
 * @return uint8_t Additional cycles.
 */
uint8_t instruction_EOR(CMos6502& mos6502, const Instruction& instruction, const std::vector<uint8_t>& bytes) {
    uint8_t word = bytes[1];
    uint8_t increment_cycles = 0;

    if (instruction.mode != InstructionAddressingMode::Immediate) {
        const auto address = address::resolve(mos6502, instruction, bytes);
        word = mos6502.Read(address.value);
        increment_cycles = address.increment_cycles;
    }

    mos6502.A() ^= word;

    set_z(mos6502);
    set_n(mos6502);

    return increment_cycles;
}

/**
 * @brief The ORA instruction transfers the memory and the accumulator to the adder which performs a binary "OR" on a bit-by-bit basis and stores the result in the accumulator.
 *
 * @param mos6502
 * @param instruction
 * @param bytes
 * @return uint8_t Additional cycles.
 */
uint8_t instruction_ORA(CMos6502& mos6502, const Instruction& instruction, const std::vector<uint8_t>& bytes) {
    uint8_t word = bytes[1];
    uint8_t increment_cycles = 0;

    if (instruction.mode != InstructionAddressingMode::Immediate) {
        const auto address = address::resolve(mos6502, instruction, bytes);
        word = mos6502.Read(address.value);
        increment_cycles = address.increment_cycles;
    }

    mos6502.A() |= word;

    set_z(mos6502);
    set_n(mos6502);

    return increment_cycles;
}

constexpr void get_logic_instructions(std::array<simpsys::mos6502::Instruction, 256>& table) {
    table[0x29] = { instruction_AND, InstructionAddressingMode::Immediate,          2, 2 };
    table[0x2D] = { instruction_AND, InstructionAddressingMode::Absolute,           3, 4 };
    table[0x3D] = { instruction_AND, InstructionAddressingMode::AbsoluteIndexedX,   3, 4 };
    table[0x39] = { instruction_AND, InstructionAddressingMode::AbsoluteIndexedY,   3, 4 };
    table[0x25] = { instruction_AND, InstructionAddressingMode::ZeroPage,           2, 3 };
    table[0x35] = { instruction_AND, InstructionAddressingMode::ZeroPageIndexedX,   2, 4 };
    table[0x21] = { instruction_AND, InstructionAddressingMode::IndexedIndirect,    2, 6 };
    table[0x31] = { instruction_AND, InstructionAddressingMode::IndirectIndexed,    2, 5 };

    table[0x2C] = { instruction_BIT, InstructionAddressingMode::Absolute,           3, 4 };
    table[0x24] = { instruction_BIT, InstructionAddressingMode::ZeroPage,           2, 3 };

    table[0x49] = { instruction_EOR, InstructionAddressingMode::Immediate,          2, 2 };
    table[0x4D] = { instruction_EOR, InstructionAddressingMode::Absolute,           3, 4 };
    table[0x5D] = { instruction_EOR, InstructionAddressingMode::AbsoluteIndexedX,   3, 4 };
    table[0x59] = { instruction_EOR, InstructionAddressingMode::AbsoluteIndexedY,   3, 4 };
    table[0x45] = { instruction_EOR, InstructionAddressingMode::ZeroPage,           2, 3 };
    table[0x55] = { instruction_EOR, InstructionAddressingMode::ZeroPageIndexedX,   2, 4 };
    table[0x41] = { instruction_EOR, InstructionAddressingMode::IndexedIndirect,    2, 6 };
    table[0x51] = { instruction_EOR, InstructionAddressingMode::IndirectIndexed,    2, 5 };

    table[0x09] = { instruction_ORA, InstructionAddressingMode::Immediate,          2, 2 };
    table[0x0D] = { instruction_ORA, InstructionAddressingMode::Absolute,           3, 4 };
    table[0x1D] = { instruction_ORA, InstructionAddressingMode::AbsoluteIndexedX,   3, 4 };
    table[0x19] = { instruction_ORA, InstructionAddressingMode::AbsoluteIndexedY,   3, 4 };
    table[0x05] = { instruction_ORA, InstructionAddressingMode::ZeroPage,           2, 3 };
    table[0x15] = { instruction_ORA, InstructionAddressingMode::ZeroPageIndexedX,   2, 4 };
    table[0x01] = { instruction_ORA, InstructionAddressingMode::IndexedIndirect,    2, 6 };
    table[0x11] = { instruction_ORA, InstructionAddressingMode::IndirectIndexed,    2, 5 };
}

}
