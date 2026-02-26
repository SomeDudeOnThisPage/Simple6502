#pragma once

#include <array>

#include "mos6502/defines.hpp"
#include "mos6502/mos6502.hpp"

namespace simpsys::mos6502 {

extern const std::array<Instruction, 256> g_InstructionTable;

namespace address {
    struct Address {
        uint16_t value;
        uint8_t increment_cycles;
    };

    const Address resolve(CMos6502& mos6502, const Instruction& instruction, const std::vector<uint8_t>& bytes);
}

void set_n(CMos6502& mos6502);
void set_n(CMos6502& mos6502, bool negative);
void set_z(CMos6502& mos6502);
void set_z(CMos6502& mos6502, bool zero);
void set_c(CMos6502& mos6502, bool carry);
void set_v(CMos6502& mos6502, bool overflow);

}
