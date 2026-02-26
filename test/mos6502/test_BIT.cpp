#include <gtest/gtest.h>
#include "common/fixtures.hpp"

using namespace simpsys::mos6502;

INSTANTIATE_TEST_SUITE_P(
    Mos6502_BIT,
    InstructionTest,
    ::testing::Values(
        InstructionTestParameter {
            "Absolute",
            0x2C,
            0b00111001, 0, 0, 0,
            {0xA5, 0x00, 0x10},
            { {0x1000, 0b11000111} },
            0b00111001, 0, 0, 0,
            4,
            {0, Flags::N | Flags::V}
        },

        InstructionTestParameter {
            "AbsoluteZero",
            0x2C,
            0b00111000, 0, 0, 0,
            {0xA5, 0x00, 0x10},
            { {0x1000, 0b11000111} },
            0b00111000, 0, 0, 0,
            4,
            {0, Flags::N | Flags::V | Flags::Z}
        }
    ),

    [](const ::testing::TestParamInfo<InstructionTestParameter>& info) {
        return info.param.qualified_name;
    }
);
