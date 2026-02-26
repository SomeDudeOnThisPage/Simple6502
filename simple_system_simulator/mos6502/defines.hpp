#pragma once

#include <cstdint>
#include <vector>

namespace simpsys::mos6502 {

enum InstructionAddressingMode {
    Accumulator,
    Relative,
    Immediate,
    Absolute,
    ZeroPage,
    Implied,
    IndirectAbsolute, // only JMP nnnn -> address = nnnn + fetch(addr(nnnn)+1)
    AbsoluteIndexedX,
    AbsoluteIndexedY,
    ZeroPageIndexedX,
    ZeroPageIndexedY,
    IndexedIndirect,
    IndirectIndexed
};

/** Enum definition of the 8-bit processor status register (PSR). */
enum Flags : uint8_t {
    /** Result Negative Flag (1 = NEG). */
    N = 1 << 7,
    /** Overflow Flag (1 = True). */
    V = 1 << 6,
    // Unused = 1 << 5,
    /** Break Command Flag (1 = BRK). */
    B = 1 << 4,
    /** Decimal Mode Flag (1 = True). */
    D = 1 << 3,
    /** Interrupt Disable Flag (1 = Disabled). */
    I = 1 << 2,
    /** Zero Flag (1 = Result Zero). */
    Z = 1 << 1,
    /** Carry Flag (1 = True). */
    C = 1 << 0
};

struct registers_t {
    uint16_t pc;
    uint8_t sp;
    uint8_t a;
    uint8_t x;
    uint8_t y;
    uint8_t ps;
};

enum RegisterIndex : uint8_t {
    SP = 0,
    A =  1,
    X =  2,
    Y =  3,
    PS = 4,
};

class CMos6502;
struct Instruction;
using InstructionCallback = uint8_t(*)(CMos6502&, const Instruction& instruction, const std::vector<uint8_t>& bytes);

struct Instruction {
    InstructionCallback callback;
    InstructionAddressingMode mode;
    std::size_t size;
    std::size_t cycles;

    constexpr uint8_t operator()(CMos6502& mos6502, const std::vector<uint8_t>& bytes) { return cycles + callback(mos6502, *this, bytes); }
};

}
