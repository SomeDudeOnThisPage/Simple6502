#include "bus.hpp"

namespace simpsys {

template <TUnsignedIntegralType TAddress, TUnsignedIntegralType TWord>
inline void Bus<TAddress, TWord>::Attach(AddressRange range, std::shared_ptr<IDevice<TAddress>> device)
{
    for (const auto& region : m_AttachedDevices) {
        if (region.range.contains(range.start) || region.range.contains(range.end)) {
            throw std::runtime_error(std::format("cannot attach device: range [{:X}-{:X}] overlaps attached region [{:X}-{:X}]", range.start, range.end, region.range.start, region.range.end));
        }
    }

    m_AttachedDevices.push_back({range, std::move(device)});
}

template <TUnsignedIntegralType TAddress, TUnsignedIntegralType TWord>
inline const typename Bus<TAddress, TWord>::AddressedRegion& Bus<TAddress, TWord>::Lookup(const TAddress address)
{
    for (const auto& region : m_AttachedDevices) {
        if (address >= region.range.start && address < region.range.end) {
            return region;
        }
    }

    throw std::runtime_error("invalid lookup");
}

template <TUnsignedIntegralType TAddress, TUnsignedIntegralType TWord>
inline void Bus<TAddress, TWord>::Write(const TAddress address, const TWord word)
{
    const auto& region = this->Lookup(address);

    for (std::size_t i = 0; i < sizeof(TWord); i++) {
        const uint8_t byte = word >> i * 8;
        region.device->WriteByte(address + i - region.range.start, byte);
    }
}

template <TUnsignedIntegralType TAddress, TUnsignedIntegralType TWord>
inline TWord Bus<TAddress, TWord>::Read(const TAddress address)
{
    const auto& region = this->Lookup(address);

    TWord word = 0;
    for (std::size_t i = 0; i < sizeof(TWord); i++) {
        const uint8_t byte = region.device->ReadByte(address + i - region.range.start);
        word |= static_cast<TWord>(byte) << (8 * i);
    }

    return word;
}

}
