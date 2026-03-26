#include <algorithm>
#include <array>
#include <exception>

#include "sm83.hpp"

namespace gb::instructions {

//
// LD Instructions
//

/**
 * Copy (aka Load) the value in register on the right into the register on the left.
 * Opcode: 0b01xxxyyy -> xxx = r (right), yyy = r' (left)
 * Cycles: 1
 * Bytes: 1
 * Flags: -
 */
void ld_r8r8(SM83& sm83, SM83::RegisterFile& reg) {
    const uint8_t opcode = reg.ir;
    sm83.FetchCycle(reg.pc++);
    sm83.Register8((opcode & 0x38) >> 3) = sm83.Register8(opcode & 0x07);
}

/**
 * Copy the value n8 into register r8.
 * Opcode: 0b00xxx110 -> xxx = r8
 * Cycles: 2
 * Bytes: 2
 * Flags: -
 */
void ld_r8_n8(SM83& sm83, SM83::RegisterFile& reg) {
    const uint8_t opcode = reg.ir;
    const uint8_t immediate = sm83.BusRead(reg.pc++);
    sm83.FetchCycle(reg.pc++);
    sm83.Register8((opcode & 0x38) >> 3) = immediate;
}

/**
 * Copy the value n16 into register r16.
 * Cycles: 3
 * Bytes: 3
 * Flags: -
 */
void ld_r16_n16(SM83& sm83, SM83::RegisterFile& reg) {
    const uint8_t opcode = reg.ir;
    const uint8_t z = sm83.BusRead(reg.pc++);
    const uint8_t w = sm83.BusRead(reg.pc++);
    const uint16_t wz = (static_cast<uint16_t>(w) << 8) | z;
    sm83.Register16((opcode >> 4) & 0x03) = wz;
    sm83.FetchCycle(reg.pc++);
}

/**
 * Copy the value in register r8 into the byte pointed to by HL.
 * Cycles: 2
 * Bytes: 1
 * Flags: -
 */
void ld_hl_r8(SM83& sm83, SM83::RegisterFile& reg) {
    sm83.BusWrite(reg.hl, sm83.Register8(reg.ir & 0x03));
    sm83.FetchCycle(reg.pc++);
}

/**
 * Copy the value n8 into the byte pointed to by HL.
 * Cycles: 3
 * Bytes: 2
 * Flags: -
 */
void ld_hl_n8(SM83& sm83, SM83::RegisterFile& reg) {
    sm83.BusWrite(reg.hl, sm83.BusRead(reg.pc++));
    sm83.FetchCycle(reg.pc++);
}

/**
 * Copy the value pointed to by HL into register r8.
 * Cycles: 2
 * Bytes: 1
 * Flags: -
 */
void ld_r8_hl(SM83& sm83, SM83::RegisterFile& reg) {
    const uint8_t opcode = reg.ir;
    const uint8_t data = sm83.BusRead(reg.hl);
    sm83.FetchCycle(reg.pc++);
    sm83.Register8((opcode & 0x38) >> 3) = data;
}

/**
 * Copy the value in register A into the byte pointed to by r16.
 * Cycles: 2
 * Bytes: 1
 * Flags: -
 */
void ld_r16_a(SM83& sm83, SM83::RegisterFile& reg, uint16_t& r16) {
    sm83.BusWrite(r16, reg.a);
    sm83.FetchCycle(reg.pc++);
}

/**
 * Copy the value in register A into the byte at address n16.
 * Cycles: 4
 * Bytes: 3
 * Flags: -
 */
void ld_n16_a(SM83& sm83, SM83::RegisterFile& reg) {
    const uint8_t z = sm83.BusRead(reg.pc++);
    const uint8_t w = sm83.BusRead(reg.pc++);
    const uint16_t wz = (static_cast<uint16_t>(w) << 8) | z;
    sm83.BusWrite(wz, reg.a);
    sm83.FetchCycle(reg.pc++);
}

/**
 * Copy the value in register A into the byte at address n16.
 * The destination address n16 is encoded as its 8-bit low byte and assumes a high byte of $FF, so it must be between $FF00 and $FFFF.
 * Cycles: 3
 * Bytes: 2
 * Flags: -
 */
void ldh_n16_a(SM83& sm83, SM83::RegisterFile& reg) {
    const uint8_t z = sm83.BusRead(reg.pc++);
    const uint16_t wz = (static_cast<uint16_t>(0xFF) << 8) | z;
    sm83.BusWrite(wz, reg.a);
    sm83.FetchCycle(reg.pc++);
}

/**
 * Copy the value in register A into the byte at address $FF00+C.
 * Cycles: 2
 * Bytes: 1
 * Flags: -
 */
void ldh_c_a(SM83& sm83, SM83::RegisterFile& reg) {
    const uint16_t wz = (static_cast<uint16_t>(0xFF) << 8) | reg.c;
    sm83.BusWrite(wz, reg.a);
    sm83.FetchCycle(reg.pc++);
}

/**
 * Copy the byte pointed to by r16 into register A.
 * Cycles: 2
 * Bytes: 1
 * Flags: -
 */
void ld_a_r16(SM83& sm83, SM83::RegisterFile& reg, uint16_t& r16) {
    const uint8_t z = sm83.BusRead(r16);
    sm83.FetchCycle(reg.pc++);
    reg.a = z;
}

/**
 * Copy the byte at address n16 into register A.
 * Cycles: 4
 * Bytes: 3
 * Flags: -
 */
void ld_a_n16(SM83& sm83, SM83::RegisterFile& reg) {
    uint8_t z = sm83.BusRead(reg.pc++);
    const uint8_t w = sm83.BusRead(reg.pc++);
    z = sm83.BusRead((static_cast<uint16_t>(w) << 8) | z);
    sm83.FetchCycle(reg.pc++);
    reg.a = z;
}

/**
 * Copy the byte at address n16 into register A.
 * The source address n16 is encoded as its 8-bit low byte and assumes a high byte of $FF, so it must be between $FF00 and $FFFF.
 * Cycles: 3
 * Bytes: 2
 * Flags: -
 */
void ldh_a_n16(SM83& sm83, SM83::RegisterFile& reg) {
    uint8_t z = sm83.BusRead(reg.pc++);
    z = sm83.BusRead((static_cast<uint16_t>(0xFF) << 8) | z);
    sm83.FetchCycle(reg.pc++);
    reg.a = z;
}

/**
 * Copy the byte at address $FF00+C into register A.
 * Cycles: 2
 * Bytes: 1
 * Flags: -
 */
void ldh_a_c(SM83& sm83, SM83::RegisterFile& reg) {
    const uint8_t z = sm83.BusRead((static_cast<uint16_t>(0xFF) << 8) | reg.c);
    sm83.FetchCycle(reg.pc++);
    reg.a = z;
}

/**
 * Copy the value in register A into the byte pointed by HL and increment HL afterwards.
 * Cycles: 2
 * Bytes: 1
 * Flags: -
 */
void ld_hli_a(SM83& sm83, SM83::RegisterFile& reg) {
    sm83.BusWrite(reg.hl++, reg.a);
    sm83.FetchCycle(reg.pc++);
}

/**
 * Copy the value in register A into the byte pointed by HL and decrement HL afterwards.
 * Cycles: 2
 * Bytes: 1
 * Flags: -
 */
void ld_hld_a(SM83& sm83, SM83::RegisterFile& reg) {
    sm83.BusWrite(reg.hl--, reg.a);
    sm83.FetchCycle(reg.pc++);
}

/**
 * Copy the value in register A into the byte pointed by HL and increment HL afterwards.
 * Cycles: 2
 * Bytes: 1
 * Flags: -
 */
void ld_a_hli(SM83& sm83, SM83::RegisterFile& reg) {
    const uint8_t z = sm83.BusRead(reg.hl++);
    sm83.FetchCycle(reg.pc++);
    reg.a = z;
}

/**
 * Copy the value in register A into the byte pointed by HL and decrement HL afterwards.
 * Cycles: 2
 * Bytes: 1
 * Flags: -
 */
void ld_a_hld(SM83& sm83, SM83::RegisterFile& reg) {
    const uint8_t z = sm83.BusRead(reg.hl--);
    sm83.FetchCycle(reg.pc++);
    reg.a = z;
}

constexpr inline void get_ld_instructions(InstructionTable& table) {
    auto& i = table.instructions;
    i[0x01] = ld_r16_n16;
    i[0x02] = [](gb::SM83& sm83, gb::SM83::RegisterFile& reg) { return ld_r16_a(sm83, reg, reg.bc); };
    i[0x06] = ld_r8_n8;
    i[0x08] = ld_r16_n16;
    i[0x0A] = [](gb::SM83& sm83, gb::SM83::RegisterFile& reg) { return ld_a_r16(sm83, reg, reg.bc); };
    i[0x0E] = ld_r8_n8;
    i[0x11] = ld_r16_n16;
    i[0x12] = [](gb::SM83& sm83, gb::SM83::RegisterFile& reg) { return ld_r16_a(sm83, reg, reg.de); };
    i[0x16] = ld_r8_n8;
    i[0x1A] = [](gb::SM83& sm83, gb::SM83::RegisterFile& reg) { return ld_a_r16(sm83, reg, reg.de); };
    i[0x1E] = ld_r8_n8;
    i[0x21] = ld_r16_n16;
    i[0x22] = ld_hli_a;
    i[0x26] = ld_r8_n8;
    i[0x2A] = ld_a_hli;
    i[0x2E] = ld_r8_n8;
    i[0x31] = ld_r16_n16;
    i[0x32] = ld_hld_a;
    i[0x36] = ld_hl_n8;
    i[0x3A] = ld_a_hld;
    i[0x3E] = ld_r8_n8;

    for (int x = 0x40; x <= 0x7F; x++) {  // set all in this span to ld r8 r8, and overwrite others... less code
        if (x == 0x76) {
            continue;  // HALT
        }
        i[x] = ld_r8r8;
    }

    i[0x46] = ld_r8_hl;
    i[0x4E] = ld_r8_hl;
    i[0x56] = ld_r8_hl;
    i[0x5E] = ld_r8_hl;
    i[0x66] = ld_r8_hl;
    i[0x6E] = ld_r8_hl;

    for (int x = 0x70; x <= 0x75; x++) {  // set all in this span to ld r8 r8, and overwrite others... less code
        i[x] = ld_hl_n8;
    }

    i[0x7E] = ld_r8_hl;
    i[0xE0] = ldh_n16_a;
    i[0xE2] = ldh_c_a;
    i[0xEA] = ld_n16_a;
    i[0xF0] = ldh_a_n16;
    i[0xF2] = ldh_a_c;
    i[0xFA] = ld_a_n16;
}

//
// Arithmetic Instructions
//

// Helper Functions
static void flag(SM83::RegisterFile& reg, const uint8_t flag, const bool set) {
    if (set) {
        reg.f |= SM83::FlagZ;
    } else {
        reg.f &= ~SM83::FlagZ;
    }
}

static bool bit(const uint8_t v, const uint8_t bit) {
    return ((v >> bit) & 0x01) != 0;
}

static void add(SM83::RegisterFile& reg, const uint8_t z, bool carry = false) {
    const uint16_t result = static_cast<uint16_t>(reg.a + z) + (carry ? (reg.f & SM83::FlagC != 0) : 0);
    reg.a = static_cast<uint8_t>(result);

    flag(reg, SM83::FlagZ, result == 0);
    flag(reg, SM83::FlagN, false);
    flag(reg, SM83::FlagH, bit(result, 3));
    flag(reg, SM83::FlagC, bit(result, 7));
}

static void subtract(SM83::RegisterFile& reg, const uint8_t z, bool carry = false) {
    const uint16_t result = static_cast<uint16_t>(reg.a - z) - (carry ? (reg.f & SM83::FlagC != 0) : 0);
    reg.a = static_cast<uint8_t>(result);

    flag(reg, SM83::FlagZ, result == 0);
    flag(reg, SM83::FlagN, true);
    flag(reg, SM83::FlagH, bit(result, 3));
    flag(reg, SM83::FlagC, bit(result, 7));
}

static void compare(SM83::RegisterFile& reg, const uint8_t z) {
    const uint16_t result = static_cast<uint16_t>(reg.a - z);

    flag(reg, SM83::FlagZ, result == 0);
    flag(reg, SM83::FlagN, true);
    flag(reg, SM83::FlagH, bit(result, 3));
    flag(reg, SM83::FlagC, bit(result, 7));
}

/**
 * Adds to the 8-bit A register, the 8-bit register r, and stores the result back into the A register.
 * Cycles: 2
 * Bytes: 2
 * Flags: Z, N = 0, H, C
 */
void add_r8(SM83& sm83, SM83::RegisterFile& reg, bool carry = false) {
    add(reg, sm83.Register8(reg.ir & 0x07), carry);
    sm83.FetchCycle(reg.pc++);
}

/**
 * Adds to the 8-bit A register, data from the absolute address specified by the 16-bit register HL, and stores the result back into the A register.
 * Cycles: 2
 * Bytes: 1
 * Flags: Z, N = 0, H, C
 */
void add_hl(SM83& sm83, SM83::RegisterFile& reg, bool carry = false) {
    add(reg, sm83.BusRead(reg.hl), carry);
    sm83.FetchCycle(reg.pc++);
}

/**
 * Adds to the 8-bit A register, the immediate data n, and stores the result back into the A register.
 * Cycles: 2
 * Bytes: 2
 * Flags: Z, N = 0, H, C
 */
void add_n8(SM83& sm83, SM83::RegisterFile& reg, bool carry = false) {
    add(reg, sm83.BusRead(reg.pc++), carry);
    sm83.FetchCycle(reg.pc++);
}

/**
 * Subtracts from the 8-bit A register, the 8-bit register r, and stores the result back into the A register.
 * Cycles: 2
 * Bytes: 1
 * Flags: Z, N = 1, H, C
 */
void sub_r8(SM83& sm83, SM83::RegisterFile& reg, bool carry = false) {
    subtract(reg, sm83.Register8(reg.ir & 0x07), carry);
    sm83.FetchCycle(reg.pc++);
}

/**
 * Subtracts from the 8-bit A register, data from the absolute address specified by the 16-bit register HL, and stores the result back into the A register.
 * Cycles: 2
 * Bytes: 1
 * Flags: Z, N = 1, H, C
 */
void sub_hl(SM83& sm83, SM83::RegisterFile& reg, bool carry = false) {
    subtract(reg, sm83.BusRead(reg.hl), carry);
    sm83.FetchCycle(reg.pc++);
}

/**
 * Subtracts from the 8-bit A register, the immediate data n, and stores the result back into the A register.
 * Cycles: 2
 * Bytes: 2
 * Flags: Z, N = 1, H, C
 */
void sub_n8(SM83& sm83, SM83::RegisterFile& reg, bool carry = false) {
    subtract(reg, sm83.BusRead(reg.pc++), carry);
    sm83.FetchCycle(reg.pc++);
}

/**
 * Subtracts from the 8-bit A register, the 8-bit register r, and updates flags based on the result.
 * This instruction is basically identical to SUB r, but does not update the A register.
 * Cycles: 1
 * Bytes: 1
 * Flags: Z, N = 1, H, C
 */
void cp_r8(SM83& sm83, SM83::RegisterFile& reg) {
    compare(reg, sm83.Register8(reg.ir & 0x07));
    sm83.FetchCycle(reg.pc++);
}

/**
 * Subtracts from the 8-bit A register, data from the absolute address specified by the 16-bit register HL, and updates flags based on the result.
 * This instruction is basically identical to SUB (HL), but does not update the A register.
 * Cycles: 2
 * Bytes: 1
 * Flags: Z, N = 1, H, C
 */
void cp_hl(SM83& sm83, SM83::RegisterFile& reg) {
    compare(reg, sm83.BusRead(reg.hl));
    sm83.FetchCycle(reg.pc++);
}

/**
 * Subtracts from the 8-bit A register, the immediate data n, and updates flags based on the result.
 * This instruction is basically identical to SUB n, but does not update the A register.
 * Cycles: 2
 * Bytes: 2
 * Flags: Z, N = 1, H, C
 */
void cp_n8(SM83& sm83, SM83::RegisterFile& reg) {
    compare(reg, sm83.BusRead(reg.pc++));
    sm83.FetchCycle(reg.pc++);
}

/**
 * Increments data in the 8-bit register r.
 * Cycles: 1
 * Bytes: 1
 * Flags: Z, N = 0, H
 */
void inc_r8(SM83& sm83, SM83::RegisterFile& reg) {
    uint8_t& r = ++sm83.Register8((reg.ir & 0x38) >> 3);
    flag(reg, SM83::FlagZ, r == 0);
    flag(reg, SM83::FlagN, false);
    flag(reg, SM83::FlagH, bit(r, 3));

    sm83.FetchCycle(reg.pc++);
}

/**
 * Increments data at the absolute address specified by the 16-bit register HL.
 * Cycles: 3
 * Bytes: 1
 * Flags: Z, N = 0, H
 */
void inc_hl(SM83& sm83, SM83::RegisterFile& reg) {
    uint8_t z = sm83.BusRead(reg.hl) + 1;
    sm83.BusWrite(reg.hl, z);
    flag(reg, SM83::FlagZ, z == 0);
    flag(reg, SM83::FlagN, false);
    flag(reg, SM83::FlagH, bit(z, 3));

    sm83.FetchCycle(reg.pc++);
}

/**
 * Decrements data in the 8-bit register r.
 * Cycles: 1
 * Bytes: 1
 * Flags: Z, N = 0, H
 */
void dec_r8(SM83& sm83, SM83::RegisterFile& reg) {
    uint8_t& r = --sm83.Register8((reg.ir & 0x38) >> 3);
    flag(reg, SM83::FlagZ, r == 0);
    flag(reg, SM83::FlagN, false);
    flag(reg, SM83::FlagH, bit(r, 3));

    sm83.FetchCycle(reg.pc++);
}

/**
 * Decrements data at the absolute address specified by the 16-bit register HL.
 * Cycles: 3
 * Bytes: 1
 * Flags: Z, N = 0, H
 */
void dec_hl(SM83& sm83, SM83::RegisterFile& reg) {
    uint8_t z = sm83.BusRead(reg.hl) - 1;
    sm83.BusWrite(reg.hl, z);
    flag(reg, SM83::FlagZ, z == 0);
    flag(reg, SM83::FlagN, false);
    flag(reg, SM83::FlagH, bit(z, 3));

    sm83.FetchCycle(reg.pc++);
}

/**
 * Performs a bitwise AND operation between the 8-bit A register and the 8-bit register r, and stores the result back into the A register.
 * Cycles: 1
 * Bytes: 1
 * Flags: Z, N = 0, H = 1, C = 0
 */
void and_r8(SM83& sm83, SM83::RegisterFile& reg) {
    reg.a &= sm83.Register8(reg.ir & 0x03);
    flag(reg, SM83::FlagZ, reg.a == 0);
    flag(reg, SM83::FlagN, false);
    flag(reg, SM83::FlagH, true);
    flag(reg, SM83::FlagC, false);

    sm83.FetchCycle(reg.pc++);
}

/**
 * Performs a bitwise AND operation between the 8-bit A register and data from the absolute address specified by the 16-bit register HL, and stores the result back into the A register.
 * Cycles: 2
 * Bytes: 1
 * Flags: Z, N = 0, H = 1, C = 0
 */
void and_hl(SM83& sm83, SM83::RegisterFile& reg) {
    reg.a &= sm83.BusRead(reg.hl);
    flag(reg, SM83::FlagZ, reg.a == 0);
    flag(reg, SM83::FlagN, false);
    flag(reg, SM83::FlagH, true);
    flag(reg, SM83::FlagC, false);

    sm83.FetchCycle(reg.pc++);
}

/**
 * Performs a bitwise AND operation between the 8-bit A register and immediate data n, and stores the result back into the A register.
 * Cycles: 2
 * Bytes: 2
 * Flags: Z, N = 0, H = 1, C = 0
 */
void and_n8(SM83& sm83, SM83::RegisterFile& reg) {
    reg.a &= sm83.BusRead(reg.pc++);
    flag(reg, SM83::FlagZ, reg.a == 0);
    flag(reg, SM83::FlagN, false);
    flag(reg, SM83::FlagH, true);
    flag(reg, SM83::FlagC, false);

    sm83.FetchCycle(reg.pc++);
}

/**
 * Performs a bitwise OR operation between the 8-bit A register and the 8-bit register r, and stores the result back into the A register.
 * Cycles: 1
 * Bytes: 1
 * Flags: Z, N = 0, H = 0, C = 0
 */
void or_r8(SM83& sm83, SM83::RegisterFile& reg) {
    reg.a |= sm83.Register8(reg.ir & 0x03);
    flag(reg, SM83::FlagZ, reg.a == 0);
    flag(reg, SM83::FlagN, false);
    flag(reg, SM83::FlagH, false);
    flag(reg, SM83::FlagC, false);

    sm83.FetchCycle(reg.pc++);
}

/**
 * Performs a bitwise OR operation between the 8-bit A register and data from the absolute address specified by the 16-bit register HL, and stores the result back into the A register.
 * Cycles: 2
 * Bytes: 1
 * Flags: Z, N = 0, H = 0, C = 0
 */
void or_hl(SM83& sm83, SM83::RegisterFile& reg) {
    reg.a |= sm83.BusRead(reg.hl);
    flag(reg, SM83::FlagZ, reg.a == 0);
    flag(reg, SM83::FlagN, false);
    flag(reg, SM83::FlagH, false);
    flag(reg, SM83::FlagC, false);

    sm83.FetchCycle(reg.pc++);
}

/**
 * Performs a bitwise OR operation between the 8-bit A register and immediate data n, and stores the result back into the A register.
 * Cycles: 2
 * Bytes: 2
 * Flags: Z, N = 0, H = 0, C = 0
 */
void or_n8(SM83& sm83, SM83::RegisterFile& reg) {
    reg.a |= sm83.BusRead(reg.pc++);
    flag(reg, SM83::FlagZ, reg.a == 0);
    flag(reg, SM83::FlagN, false);
    flag(reg, SM83::FlagH, false);
    flag(reg, SM83::FlagC, false);

    sm83.FetchCycle(reg.pc++);
}

/**
 * Performs a bitwise XOR operation between the 8-bit A register and the 8-bit register r, and stores the result back into the A register.
 * Cycles: 1
 * Bytes: 1
 * Flags: Z, N = 0, H = 0, C = 0
 */
void xor_r8(SM83& sm83, SM83::RegisterFile& reg) {
    reg.a ^= sm83.Register8(reg.ir & 0x03);
    flag(reg, SM83::FlagZ, reg.a == 0);
    flag(reg, SM83::FlagN, false);
    flag(reg, SM83::FlagH, false);
    flag(reg, SM83::FlagC, false);

    sm83.FetchCycle(reg.pc++);
}

/**
 * Performs a bitwise XOR operation between the 8-bit A register and data from the absolute address specified by the 16-bit register HL, and stores the result back into the A register.
 * Cycles: 2
 * Bytes: 1
 * Flags: Z, N = 0, H = 0, C = 0
 */
void xor_hl(SM83& sm83, SM83::RegisterFile& reg) {
    reg.a ^= sm83.BusRead(reg.hl);
    flag(reg, SM83::FlagZ, reg.a == 0);
    flag(reg, SM83::FlagN, false);
    flag(reg, SM83::FlagH, false);
    flag(reg, SM83::FlagC, false);

    sm83.FetchCycle(reg.pc++);
}

/**
 * Performs a bitwise XOR operation between the 8-bit A register and immediate data n, and stores the result back into the A register.
 * Cycles: 2
 * Bytes: 2
 * Flags: Z, N = 0, H = 0, C = 0
 */
void xor_n8(SM83& sm83, SM83::RegisterFile& reg) {
    reg.a ^= sm83.BusRead(reg.pc++);
    flag(reg, SM83::FlagZ, reg.a == 0);
    flag(reg, SM83::FlagN, false);
    flag(reg, SM83::FlagH, false);
    flag(reg, SM83::FlagC, false);

    sm83.FetchCycle(reg.pc++);
}

void ccf(SM83& sm83, SM83::RegisterFile& reg) {
    flag(reg, SM83::FlagN, false);
    flag(reg, SM83::FlagH, false);
    flag(reg, SM83::FlagC, (reg.f & SM83::FlagC == 0));
    sm83.FetchCycle(reg.pc++);
}

void scf(SM83& sm83, SM83::RegisterFile& reg) {
    flag(reg, SM83::FlagN, false);
    flag(reg, SM83::FlagH, false);
    flag(reg, SM83::FlagC, true);
    sm83.FetchCycle(reg.pc++);
}

// TODO
void daa(SM83& sm83, SM83::RegisterFile& reg) {
    // noo its the same shii as with the 6502 :(
    nop(sm83, reg);
}

void cpl(SM83& sm83, SM83::RegisterFile& reg) {
    reg.a = ~reg.a;
    flag(reg, SM83::FlagN, true);
    flag(reg, SM83::FlagH, true);
    sm83.FetchCycle(reg.pc++);
}

//
// 16-bit Arithmethic Instructions.
//

constexpr inline void get_arithmetic_instructions(InstructionTable& table) {
}

//
// "Other" Instructions
//
void nop(SM83& sm83, SM83::RegisterFile& reg) {
    sm83.FetchCycle(reg.pc++);
}

constexpr InstructionTable::InstructionTable() : instructions() {
    get_ld_instructions(*this);
    get_arithmetic_instructions(*this);
}

}  // namespace gb::instructions
