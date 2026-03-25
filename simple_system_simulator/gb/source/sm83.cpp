#include <array>

#include "sm83.hpp"
#include "sm83_instructions.cpp"

namespace gb {

static constexpr gb::instructions::InstructionTable g_InstructionTable = gb::instructions::InstructionTable();

gb::SM83::SM83(std::shared_ptr<simpsys::Bus<uint16_t, uint8_t>> bus) : m_RegisterFile({}), m_AddressDataBus(bus) {}

void SM83::Cycle() {
    g_InstructionTable[m_RegisterFile.ir](*this, this->m_RegisterFile);
}

void SM83::FetchCycle(const uint16_t address) {
    // TODO: check for interrupts in this place...
    m_RegisterFile.ir = m_AddressDataBus->Read(address);
}

uint8_t SM83::BusRead(const uint16_t address) {
    return m_AddressDataBus->Read(address);
}

void SM83::BusWrite(const uint16_t address, const uint8_t data) {
    m_AddressDataBus->Write(address, data);
}

#ifndef NDEBUG
SM83::RegisterFile& gb::SM83::R() { return m_RegisterFile; }
#endif  // NDEBUG

uint8_t& SM83::Register8(const uint8_t index) {
    switch (index) {
        case 0:
            return m_RegisterFile.b;
        case 1:
            return m_RegisterFile.c;
        case 2:
            return m_RegisterFile.d;
        case 3:
            return m_RegisterFile.e;
        case 4:
            return m_RegisterFile.h;
        case 5:
            return m_RegisterFile.l;
        case 6:
            // this case is likely a bug
            // https://gbdev.io/pandocs/CPU_Instruction_Set.html
            // r8: 6 = [hl]? What does this mean?
            // this does not generate any failed tests, however...
            return m_RegisterFile.l;
        case 7:
            return m_RegisterFile.a;
        default:
            break;
    }

    throw std::range_error("invalid register index");
}

uint16_t& SM83::Register16(const uint8_t index, const RegisterIndexType type) {
    switch (index) {
        case 0:
            return m_RegisterFile.bc;
        case 1:
            return m_RegisterFile.de;
        case 2:
            return m_RegisterFile.hl;  // TODO: special case hl+
        case 3:
            if (type == RegisterIndexType::Stack) {
                return m_RegisterFile.af;
            } else if (type == RegisterIndexType::Memory) {
                return m_RegisterFile.hl;  // TODO: special case hl-
            } else {
                return m_RegisterFile.sp;
            }
    }

    throw std::range_error("invalid register index");
}

}  // namespace gb
