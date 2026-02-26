#include <iostream>
#include <utility>

#include "mos6502/instruction_table.hpp"
#include "mos6502/mos6502.hpp"

#include "mos6502/instructions/load_store_instuctions.inl"
#include "mos6502/instructions/logic_instructions.inl"
#include "mos6502/instructions/shift_instructions.inl"
#include "mos6502/instructions/transfer_instructions.inl"
#include "mos6502/instructions/increment_instructions.inl"

#include "instruction_table.hpp"

namespace simpsys::mos6502 {

uint8_t instruction_NOP(CMos6502& mos6502, const Instruction& instruction, const std::vector<uint8_t>& bytes) {
    return 0;
}

constexpr std::array<Instruction, 256> make() {
    std::array<Instruction, 256> table{};

    instructions::get_load_store_instructions(table);
    instructions::get_logic_instructions(table);
    instructions::get_shift_instructions(table);
    instructions::get_transfer_instructions(table);
    instructions::get_increment_instructions(table);

    table[0xEA] = { instruction_NOP, InstructionAddressingMode::Implied, 1, 2 };
    return table;
}

const std::array<Instruction, 256> g_InstructionTable = make();

void set_n(CMos6502& mos6502) {
    if ((mos6502.A() & 0b10000000) != 0) {
        mos6502.Flags() |= Flags::N;
    } else {
        mos6502.Flags() &= ~Flags::N;
    }
}

void set_n(CMos6502 &mos6502, bool negative) {
    mos6502.Flags() = negative
        ? mos6502.Flags() | Flags::N
        : mos6502.Flags() & ~Flags::N;
}

void set_z(CMos6502& mos6502) {
    if (mos6502.A() == 0x00) {
        mos6502.Flags() |= Flags::Z;
    } else {
        mos6502.Flags() &= ~Flags::Z;
    }
}

void set_z(CMos6502 &mos6502, bool zero) {
    mos6502.Flags() = (zero
        ? mos6502.Flags() | Flags::Z
        : mos6502.Flags() & ~Flags::Z);
}

void set_c(CMos6502 &mos6502, bool carry) {
    mos6502.Flags() = carry
        ? mos6502.Flags() | Flags::C
        : mos6502.Flags() & ~Flags::C;
}

void set_v(CMos6502 &mos6502, bool overflow) {
    mos6502.Flags() = overflow
        ? mos6502.Flags() | Flags::V
        : mos6502.Flags() & ~Flags::V;
}

}

namespace simpsys::mos6502::address {

const Address zero_page_address(const uint8_t reg, const std::vector<uint8_t>& bytes) {
    // trunctate carry if page is crossed... https://8bitworkshop.com/docs/chips/m6502/modes/zeropage-x.html
    return { ((static_cast<uint16_t>(bytes[2]) << 8 | static_cast<uint16_t>(bytes[1])) + static_cast<uint16_t>(reg)) & 0xFF, static_cast<uint8_t>(0) };
}

const Address absolute_address(const std::vector<uint8_t>& bytes) {
    return { (static_cast<uint16_t>(bytes[2]) << 8) | static_cast<uint16_t>(bytes[1]), false };
}

const Address absolute_indexed_address(const uint8_t reg, const std::vector<uint8_t>& bytes) {
    const uint16_t base_address = static_cast<uint16_t>(bytes[2] << 8 | bytes[1]);
    const uint16_t offset = static_cast<uint16_t>(reg);
    return { base_address + offset, ((base_address & 0xFF) + offset) >= 0x100 };
}

const Address indexed_indirect_address(CMos6502& mos6502, const uint8_t reg, const std::vector<uint8_t>& bytes) {
    const uint8_t index = bytes[1] + reg; // carry is discarded
    return { (mos6502.Read(index + 1) << 8) | mos6502.Read(index), static_cast<uint8_t>(0) };
}

const Address indirect_indexed_address(CMos6502& mos6502, const uint8_t reg, const std::vector<uint8_t>& bytes) {
    // use bytes[1] + 1 & 0x00FF instead of bytes[2] to wrap in zero page!
    const uint16_t base_address = static_cast<uint16_t>(mos6502.Read((bytes[1] + 1) & 0x00FF)) << 8 | static_cast<uint16_t>(mos6502.Read(bytes[1]));
    const uint16_t offset = static_cast<uint16_t>(reg);
    return { static_cast<uint16_t>(base_address + offset), static_cast<uint8_t>((base_address & 0x00FF) + offset > 0xFF) };
}

const Address resolve(CMos6502& mos6502, const Instruction& instruction, const std::vector<uint8_t>& bytes) {
    switch (instruction.mode) {
        case InstructionAddressingMode::ZeroPage: {
            return { static_cast<uint16_t>(bytes[1]), static_cast<uint8_t>(0) };
        }
        case InstructionAddressingMode::ZeroPageIndexedX: {
            return zero_page_address(mos6502.X(), bytes);
        }
        case InstructionAddressingMode::Absolute: {
            return absolute_address(bytes);
        }
        case InstructionAddressingMode::AbsoluteIndexedX: {
            return absolute_indexed_address(mos6502.X(), bytes);
        }
        case InstructionAddressingMode::AbsoluteIndexedY: {
            return absolute_indexed_address(mos6502.Y(), bytes);
        }
        case InstructionAddressingMode::IndexedIndirect: {
            return indexed_indirect_address(mos6502, mos6502.X(), bytes);
        }
        case InstructionAddressingMode::IndirectIndexed: {
            return indirect_indexed_address(mos6502, mos6502.Y(), bytes);
        }
        default: {
            throw new std::runtime_error("addressing for non-memory-addressed instruction modes must be handled on a per-instruction basis");
        }
    }
}
}
