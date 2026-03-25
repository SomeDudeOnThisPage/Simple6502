#ifndef GB_SM83_HPP__
#define GB_SM83_HPP__

// disable warning of anonymous structs, in our case we want this behaviour in the union of the RegisterFile...
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpedantic"

#include <cstdint>
#include <memory>

#include "bus.hpp"

namespace gb {

class SM83 {
   public:
    static const uint8_t FlagZ = 1 << 7;
    static const uint8_t FlagN = 1 << 6;
    static const uint8_t FlagH = 1 << 5;
    static const uint8_t FlagC = 1 << 4;

    enum class RegisterIndexType : uint8_t {
        Default,
        Stack,
        Memory
    };

    struct RegisterFile {
        /** 16-bit program counter register. */
        uint16_t pc;
        /** 16-bit stack pointer register. */
        uint16_t sp;
        /** 8-bit instruction register. */
        uint8_t ir;
        /** what */
        uint8_t ie;
        /** 16-bit accumulator and flags a/f register. */
        union {
            struct {
                uint8_t f;
                uint8_t a;
            };
            uint16_t af;
        };
        /** 16-bit general purpose b/c register. */
        union {
            struct {
                uint8_t c;
                uint8_t b;
            };
            uint16_t bc;
        };
        /** 16-bit general purpose d/e register. */
        union {
            struct {
                uint8_t e;
                uint8_t d;
            };
            uint16_t de;
        };
        /** 16-bit general purpose h/l register. */
        union {
            struct {
                uint8_t l;
                uint8_t h;
            };
            uint16_t hl;
        };
    };

    /**
     * Create an instance of a SM83, and attach it to @param[in] bus a 8/16-bit data/address bus.
     */
    SM83(std::shared_ptr<simpsys::Bus<uint16_t, uint8_t>> bus);
    ~SM83() = default;

    /**
     * Step a single Decode->Execute->Fetch cycle.
     */
    void Cycle();

    /**
     * Fetches the next byte at register.pc, checks and handles interrupts, and places the byte in register.ir.
     * @param[in] address The address to fetch from, usually register.pc (use register.pc++ to increment pc after this operation).
     */
    void FetchCycle(const uint16_t address);

    /**
     * Reads a byte from the attached bus.
     * @param[in] address The address to fetch from.
     * @return The read byte.
     */
    uint8_t BusRead(const uint16_t address);

    /**
     * Writes a byte to a specified address in memory.
     * @param[in] address The address to write to.
     * @param[in] data The byte to write.
     */
    void BusWrite(const uint16_t address, const uint8_t data);

    /**
     * Returns a reference to an 8-bit register value by its respective 8-bit register index.
     * For more information, reference <a href="https://gbdev.io/pandocs/CPU_Instruction_Set.html#cpu-instruction-set">this table on gbdev.io</a>.
     * @param[in] index The register index.
     * @return 8-bit register value reference.
     */
    uint8_t& Register8(const uint8_t index);

    /**
     * Returns a reference to a 16-bit register-pair value by its respective 16-bit register index.
     * For more information, reference <a href="https://gbdev.io/pandocs/CPU_Instruction_Set.html#cpu-instruction-set">this table on gbdev.io</a>.
     * @param[in] index The register index.
     * @param[in] type The type to index the registers by, including Default, Memory and Stack addressing.
     * @return 16-bit register-pair value reference.
     */
    uint16_t& Register16(const uint8_t index, const RegisterIndexType type = RegisterIndexType::Default);

#ifndef NDEBUG
    /**
     * Shortcut to access the internal register file, for testing purposes.
     * @return The register file.
     */
    RegisterFile& R();
#endif  // NDEBUG

   private:
    RegisterFile m_RegisterFile;
    uint8_t m_Interrupt;
    std::shared_ptr<simpsys::Bus<uint16_t, uint8_t>> m_AddressDataBus;
};

}  // namespace gb

namespace gb::instructions {
using InstructionCallback = void (*)(gb::SM83&, gb::SM83::RegisterFile&);

/**
 * @brief Lookup table containing all non-prefixed and prefixed instruction callbacks.
 * @note Instantiate as a constexpr gb::instructions::InstructionTable.
 */
struct InstructionTable {
    std::array<gb::instructions::InstructionCallback, 256> instructions;

    constexpr const gb::instructions::InstructionCallback& operator[](const uint8_t index) const {
        return instructions[index];
    };

    constexpr InstructionTable();
};
}  // namespace gb::instructions

#endif  // GB_SM83_HPP__
