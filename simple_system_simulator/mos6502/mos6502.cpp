#include "mos6502.hpp"

namespace simpsys::mos6502 {

CMos6502::CMos6502(simpsys::Bus<uint16_t, uint8_t>& address_bus) : m_AddressBus(address_bus) {
}

uint8_t CMos6502::Read(const uint16_t address) {
    return m_AddressBus.Read(address);
}

void CMos6502::Write(const uint16_t address, const uint8_t data) {
    m_AddressBus.Write(address, data);
}

uint8_t& CMos6502::operator[](RegisterIndex i) {
    return m_Registers[i];
}

uint8_t& CMos6502::A() {
    return m_Registers[RegisterIndex::A];
}

uint8_t& CMos6502::X() {
    return m_Registers[RegisterIndex::X];
}

uint8_t& CMos6502::Y() {
    return m_Registers[RegisterIndex::Y];
}

uint8_t& CMos6502::StackPointer() {
    return m_Registers[RegisterIndex::SP];
}

uint8_t& CMos6502::Flags() {
    return m_Registers[RegisterIndex::PS];
}

}
