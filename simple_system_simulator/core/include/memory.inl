#include "memory.hpp"

namespace simpsys
{

template <TUnsignedIntegralType TAddress>
inline Memory<TAddress>::Memory(uint32_t size_bytes) : m_Data(size_bytes)
{
}

template <TUnsignedIntegralType TAddress>
inline uint8_t Memory<TAddress>::ReadByte(const TAddress address)
{
    if (address > m_Data.size()) {
        throw std::runtime_error(std::format("address {:X} out of memory range {:X}", address, m_Data.size()));
    }

    return m_Data.at(address);
}

template <TUnsignedIntegralType TAddress>
inline void Rom<TAddress>::WriteByte(const TAddress address, const uint8_t word)
{
    throw std::runtime_error("attempted write to read-only memory segment");
}

template <TUnsignedIntegralType TAddress>
inline void Ram<TAddress>::WriteByte(const TAddress address, const uint8_t word)
{
    if (address > this->m_Data.size()) {
        throw std::runtime_error(std::format("address {:X} out of memory range {:X}", address, this->m_Data.size()));
    }

    this->m_Data.at(address) = word;
}

}
