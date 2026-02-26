#include <gtest/gtest.h>
#include "common/fixtures.hpp"

using namespace simpsys::mos6502;

INSTANTIATE_TEST_SUITE_P(
    Mos6502_ROL,
    InstructionTest,
    ::testing::Values(
        InstructionTestParameter {
            "Accumulator",
            0x2A,
            0b11000001, 0, 0, 0,
            {0x2A},
            {},
            0b10000010, 0, 0, 0,
            2,
            {0, Flags::N | Flags::C}
        },

        InstructionTestParameter {
            "AccumulatorCarry",
            0x2A,
            0b01000001, 0, 0, Flags::C,
            {0x2A},
            {},
            0b10000011, 0, 0, 0,
            2,
            {0, Flags::N}
        }
    ),

    [](const ::testing::TestParamInfo<InstructionTestParameter>& info) {
        return info.param.qualified_name;
    }
);

INSTANTIATE_TEST_SUITE_P(
    Mos6502_ROR,
    InstructionTest,
    ::testing::Values(
        InstructionTestParameter {
            "Accumulator",
            0x6A,
            0b11000001, 0, 0, 0,
            {0x6A},
            {},
            0b01100000, 0, 0, 0,
            2,
            {0, Flags::C}
        },

        InstructionTestParameter {
            "AccumulatorCarry",
            0x6A,
            0b11000001, 0, 0, Flags::C,
            {0x6A},
            {},
            0b11100000, 0, 0, 0,
            2,
            {0, Flags::N | Flags::C}
        }
    ),

    [](const ::testing::TestParamInfo<InstructionTestParameter>& info) {
        return info.param.qualified_name;
    }
);
