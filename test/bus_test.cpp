#include <gtest/gtest.h>
#include <cstdint>
#include <memory>
#include <vector>

#include "bus.hpp"
#include "device.hpp"

using namespace simpsys;

template<typename TAddress>
class MockDevice : public IDevice<TAddress> {
public:
    struct WriteRecord {
        TAddress address;
        uint8_t value;
    };

    std::vector<WriteRecord> writes;
    std::unordered_map<TAddress, uint8_t> storage;

    uint8_t ReadByte(const TAddress address) override {
        return storage[address];
    }

    void WriteByte(const TAddress address, const uint8_t value) override {
        writes.push_back({address, value});
        storage[address] = value;
    }
};

template<typename TAddress, typename TWord>
struct BusConfig {
    using Address = TAddress;
    using Word = TWord;
};

using TestConfigs = ::testing::Types<
    BusConfig<uint16_t, uint16_t>,
    BusConfig<uint32_t, uint32_t>,
    BusConfig<uint32_t, uint64_t>
>;

template<typename T>
class BusTypedTest : public ::testing::Test {
public:
    using Address = typename T::Address;
    using Word = typename T::Word;

    static constexpr Address BASE = 0x1000;

    void SetUp() override {
        device = std::make_unique<MockDevice<Address>>();
        raw = device.get();

        bus.Attach({BASE, BASE + 0x0FF}, std::move(device));
    }

protected:
    Bus<Address, Word> bus;
    std::unique_ptr<MockDevice<Address>> device;
    MockDevice<Address>* raw;
};

TYPED_TEST_SUITE(BusTypedTest, TestConfigs);

TYPED_TEST(BusTypedTest, WriteTranslatesLittleEndian) {
    using Address = typename TestFixture::Address;
    using Word = typename TestFixture::Word;

    constexpr Word value = static_cast<Word>(0x1122334455667788ULL);
    constexpr size_t wordSize = sizeof(Word);

    for (Address offset : {Address(0), Address(4)}) {
        this->raw->writes.clear();
        this->bus.Write(TestFixture::BASE + offset, value);

        ASSERT_EQ(this->raw->writes.size(), wordSize);

        for (size_t i = 0; i < wordSize; ++i) {
            EXPECT_EQ(this->raw->writes[i].address, offset + i);
            uint8_t expected = static_cast<uint8_t>(value >> (8 * i));
            EXPECT_EQ(this->raw->writes[i].value, expected);
        }
    }
}

TYPED_TEST(BusTypedTest, ReadReconstructsWord) {
    using Word = typename TestFixture::Word;

    constexpr Word expected = static_cast<Word>(0xAABBCCDDEEFF0011ULL);

    constexpr size_t wordSize = sizeof(Word);

    for (size_t i = 0; i < wordSize; ++i) {
        this->raw->storage[i] = static_cast<uint8_t>(expected >> (8 * i));
    }

    Word result = this->bus.Read(TestFixture::BASE);
    EXPECT_EQ(result, expected);
}

TYPED_TEST(BusTypedTest, UnmappedAddressThrow) {
    using Address = typename TestFixture::Address;
    using Word = typename TestFixture::Word;

    EXPECT_THROW(
        this->bus.Write(static_cast<Address>(0xFFFF), Word{1}),
        std::runtime_error
    );
}
