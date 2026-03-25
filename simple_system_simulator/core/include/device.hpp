#pragma once

#include "simple_system_simulator.hpp"

namespace simpsys {

template <TUnsignedIntegralType TAddress>
class IDevice {
public:
    virtual ~IDevice() = default;

    virtual void WriteByte(const TAddress address, const uint8_t byte) = 0;
    virtual uint8_t ReadByte(const TAddress address) = 0;
};

}
