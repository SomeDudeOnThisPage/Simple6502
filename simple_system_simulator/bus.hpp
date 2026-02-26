#pragma once

#include <concepts>
#include <format>
#include <memory>
#include <vector>
#include <unordered_map>

#include "simple_system_simulator.hpp"
#include "device.hpp"

namespace simpsys {

template<TUnsignedIntegralType TAddress, TUnsignedIntegralType TWord>
class Bus {
public:
    struct AddressRange {
        TAddress start;
        TAddress end;

        constexpr TAddress size() const noexcept {
            return end - start;
        }

        constexpr bool contains(TAddress address) const noexcept {
            return address >= start && address < end;
        }
    };

    void Attach(AddressRange range, std::unique_ptr<IDevice<TAddress>> device);
    void Write(const TAddress address, const TWord word);
    TWord Read(const TAddress address);

private:
    struct AddressedRegion {
        AddressRange range;
        std::unique_ptr<IDevice<TAddress>> device;
    };

    std::vector<AddressedRegion> m_AttachedDevices;

    const AddressedRegion& Lookup(const TAddress address);

};

}

#include <bus.inl>
