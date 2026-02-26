#pragma once

#include <array>
#include <cstdint>
#include <functional>
#include <memory>

#include "bus.hpp"
#include "defines.hpp"
#include "instruction_table.hpp"

namespace simpsys::mos6502 {

constexpr std::array<uint32_t, 2> STACK_ADDRESS { 0x0100, 0x01FF };

class CMos6502 {
public:
    CMos6502(simpsys::Bus<uint16_t, uint8_t>& address_bus);

    uint8_t Read(const uint16_t address);
    void Write(const uint16_t address, const uint8_t data);

    uint8_t& operator[](RegisterIndex i);

    uint8_t& A();
    uint8_t& X();
    uint8_t& Y();
    uint8_t& StackPointer();
    uint8_t& Flags();

private:
    simpsys::Bus<uint16_t, uint8_t>& m_AddressBus;
    uint16_t m_ProgramCounter;
    uint8_t m_Registers[5];
};

}
