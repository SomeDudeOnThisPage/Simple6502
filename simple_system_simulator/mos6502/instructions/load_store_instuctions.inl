#pragma once

#include <array>

#include "mos6502/instruction_table.hpp"
#include "mos6502/mos6502.hpp"

namespace simpsys::mos6502::instructions {

/**
 * @brief When instruction LDA is executed by the microprocessor, data is transferred from memory to the accumulator and stored in the accumulator.
 *
 * @param mos6502
 * @param instruction
 * @param bytes
 * @param cycles
 * @return uint8_t Additional cycles.
 */
uint8_t instruction_LDA(CMos6502& mos6502, const Instruction& instruction, const std::vector<uint8_t>& bytes) {
    bool increment_cycles = false;

    if (instruction.mode == InstructionAddressingMode::Immediate) {
        mos6502.A() = bytes[1];
    } else {
        const auto address = address::resolve(mos6502, instruction, bytes);
        mos6502.A() = mos6502.Read(address.value);
        increment_cycles = address.increment_cycles;
    }

    simpsys::mos6502::set_n(mos6502);
    simpsys::mos6502::set_z(mos6502);
    return increment_cycles;
}

/**
 * @brief Load the index register X from memory.
 *
 * @param mos6502
 * @param instruction
 * @param bytes
 * @param size
 * @return uint8_t Additional cycles.
 */
uint8_t instruction_LDX(CMos6502& mos6502, const Instruction& instruction, const std::vector<uint8_t>& bytes) {
    uint8_t increment_cycles = 0;

    if (instruction.mode == InstructionAddressingMode::Immediate) {
        mos6502[X] = bytes[1];
    } else {
        const auto address = address::resolve(mos6502, instruction, bytes);
        mos6502[X] = mos6502.Read(address.value);
        increment_cycles = address.increment_cycles;
    }

    set_n(mos6502, (mos6502[X] & 0b10000000) != 0);
    set_z(mos6502, mos6502[X] == 0);
    return increment_cycles;
}

/**
 * @brief Load the index register Y from memory.
 *
 * @param mos6502
 * @param instruction
 * @param bytes
 * @param size
 * @return uint8_t Additional cycles.
 */
uint8_t instruction_LDY(CMos6502& mos6502, const Instruction& instruction, const std::vector<uint8_t>& bytes) {
    uint8_t increment_cycles = 0;

    if (instruction.mode == InstructionAddressingMode::Immediate) {
        mos6502[Y] = bytes[1];
    } else {
        const auto address = address::resolve(mos6502, instruction, bytes);
        mos6502[Y] = mos6502.Read(address.value);
        increment_cycles = address.increment_cycles;
    }

    set_n(mos6502, (mos6502[Y] & 0b10000000) != 0);
    set_z(mos6502, mos6502[Y] == 0);
    return increment_cycles;
}

/**
 * @brief This instruction transfers the contents of the accumulator to memory.
 *
 * No increment on page crossed.
 *
 * @param mos6502
 * @param instruction
 * @param bytes
 * @param size
 * @return uint8_t Additional cycle.
 */
uint8_t instruction_STA(CMos6502& mos6502, const Instruction& instruction, const std::vector<uint8_t>& bytes) {
    const auto address = address::resolve(mos6502, instruction, bytes);
    mos6502.Write(address.value, mos6502.A());
    return address.increment_cycles;
}

/**
 * @brief This instruction transfers the contents of the X register to memory.
 *
 * No increment on page crossed.
 *
 * @param mos6502
 * @param instruction
 * @param bytes
 * @param cycles
 * @return uint8_t Additional cycles.
 */
uint8_t instruction_STX(CMos6502& mos6502, const Instruction& instruction, const std::vector<uint8_t>& bytes) {
    const auto address = address::resolve(mos6502, instruction, bytes);
    mos6502.Write(address.value, mos6502.X());
    return address.increment_cycles;
}

/**
 * @brief This instruction transfers the contents of the Y register to memory.
 *
 * No increment on page crossed.
 *
 * @param mos6502
 * @param instruction
 * @param bytes
 * @param size
 * @return uint8_t Additional cycles.
 */
uint8_t instruction_STY(CMos6502& mos6502, const Instruction& instruction, const std::vector<uint8_t>& bytes) {
    const auto address = address::resolve(mos6502, instruction, bytes);
    mos6502.Write(address.value, mos6502.Y());
    return address.increment_cycles;
}

constexpr void get_load_store_instructions(std::array<simpsys::mos6502::Instruction, 256>& table) {
    table[0xA9] = { instruction_LDA, InstructionAddressingMode::Immediate,        2, 2 };
    table[0xAD] = { instruction_LDA, InstructionAddressingMode::Absolute,         3, 4 };
    table[0xBD] = { instruction_LDA, InstructionAddressingMode::AbsoluteIndexedX, 3, 4 };
    table[0xB9] = { instruction_LDA, InstructionAddressingMode::AbsoluteIndexedY, 3, 4 };
    table[0xA5] = { instruction_LDA, InstructionAddressingMode::ZeroPage,         2, 3 };
    table[0xB5] = { instruction_LDA, InstructionAddressingMode::ZeroPageIndexedX, 2, 4 };
    table[0xA1] = { instruction_LDA, InstructionAddressingMode::IndexedIndirect,  2, 6 };
    table[0xB1] = { instruction_LDA, InstructionAddressingMode::IndirectIndexed,  2, 5 };

    table[0xA2] = { instruction_LDX, InstructionAddressingMode::Immediate,        2, 2 };
    table[0xAE] = { instruction_LDX, InstructionAddressingMode::Absolute,         3, 4 };
    table[0xBE] = { instruction_LDX, InstructionAddressingMode::AbsoluteIndexedY, 3, 4 };
    table[0xA6] = { instruction_LDX, InstructionAddressingMode::ZeroPage,         2, 3 };
    table[0xB6] = { instruction_LDX, InstructionAddressingMode::ZeroPageIndexedY, 2, 4 };

    table[0xA0] = { instruction_LDY, InstructionAddressingMode::Immediate,        2, 2 };
    table[0xAC] = { instruction_LDY, InstructionAddressingMode::Absolute,         3, 4 };
    table[0xBC] = { instruction_LDY, InstructionAddressingMode::AbsoluteIndexedX, 3, 4 };
    table[0xA4] = { instruction_LDY, InstructionAddressingMode::ZeroPage,         2, 3 };
    table[0xB4] = { instruction_LDY, InstructionAddressingMode::ZeroPageIndexedX, 2, 4 };

    table[0x8D] = { instruction_STA, InstructionAddressingMode::Absolute,         3, 4 };
    table[0x9D] = { instruction_STA, InstructionAddressingMode::AbsoluteIndexedX, 3, 5 };
    table[0x99] = { instruction_STA, InstructionAddressingMode::AbsoluteIndexedY, 3, 5 };
    table[0x85] = { instruction_STA, InstructionAddressingMode::ZeroPage,         2, 4 };
    table[0x95] = { instruction_STA, InstructionAddressingMode::ZeroPageIndexedX, 2, 5 };
    table[0x81] = { instruction_STA, InstructionAddressingMode::IndexedIndirect,  2, 6 };
    table[0x91] = { instruction_STA, InstructionAddressingMode::IndirectIndexed,  2, 6 };

    table[0x8E] = { instruction_STX, InstructionAddressingMode::Absolute,         3, 4 };
    table[0x86] = { instruction_STX, InstructionAddressingMode::ZeroPage,         2, 3 };
    table[0x96] = { instruction_STX, InstructionAddressingMode::ZeroPageIndexedY, 2, 4 };

    table[0x8C] = { instruction_STY, InstructionAddressingMode::Absolute,         3, 4 };
    table[0x84] = { instruction_STY, InstructionAddressingMode::ZeroPage,         2, 3 };
    table[0x94] = { instruction_STY, InstructionAddressingMode::ZeroPageIndexedY, 2, 4 };
}

}
