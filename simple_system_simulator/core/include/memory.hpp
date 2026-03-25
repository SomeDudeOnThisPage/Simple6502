#pragma once

#include <format>
#include <memory>
#include <vector>

#include "simple_system_simulator.hpp"
#include "device.hpp"

namespace simpsys
{

template <TUnsignedIntegralType TAddress>
class Memory : public IDevice<TAddress> {
public:
    Memory(uint32_t size_bytes);
    uint8_t ReadByte(const TAddress address);

protected:
    std::vector<uint8_t> m_Data;
};

template <TUnsignedIntegralType TAddress>
class Rom : public Memory<TAddress> {
public:
    Rom(uint32_t size_bytes) : Memory<TAddress>(size_bytes) {};
    void WriteByte(const TAddress address, const uint8_t word) override;
};

template <TUnsignedIntegralType TAddress>
class Ram : public Memory<TAddress> {
public:
    Ram(uint32_t size_bytes) : Memory<TAddress>(size_bytes) {};
    void WriteByte(const TAddress address, const uint8_t word) override;
};

}

#include "memory.inl"
