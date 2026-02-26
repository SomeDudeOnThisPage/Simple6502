#include <gtest/gtest.h>
#include "common/fixtures.hpp"

using namespace simpsys::mos6502;

INSTANTIATE_TEST_SUITE_P(
    Mos6502_LogicInstructions,
    InstructionTest,
    ::testing::Values(
        InstructionTestParameter {
            "AND_Immediate",
            0x29,
            0b01010101, 0, 0, 0,
            {0x29, 0b01000111},
            {},
            0b01000101, 0, 0, 0,
            2,
            {0, 0}
        },

        InstructionTestParameter {
            "AND_Addressed",
            0x2D,
            0b01010101, 0, 0, 0,
            {0xA5, 0x00, 0x10},
            { {0x1000, 0b01000111} },
            0b01000101, 0, 0, 0,
            4,
            {0, 0}
        },

        InstructionTestParameter {
            "EOR_Immediate",
            0x49,
            0b01010101, 0, 0, 0,
            {0x49, 0b01000111},
            {},
            0b00010010, 0, 0, 0,
            2,
            {0, 0}
        },

        InstructionTestParameter {
            "EOR_Addressed",
            0x4D,
            0b01010101, 0, 0, 0,
            {0x4D, 0x00, 0x10},
            { {0x1000, 0b01000111} },
            0b00010010, 0, 0, 0,
            4,
            {0, 0}
        },

        InstructionTestParameter {
            "ORA_Immediate",
            0x09,
            0b01010101, 0, 0, 0,
            {0x09, 0b01000111},
            {},
            0b01010111, 0, 0, 0,
            2,
            {0, 0}
        },

        InstructionTestParameter {
            "ORA_Addressed",
            0x0D,
            0b01010101, 0, 0, 0,
            {0x0D, 0x00, 0x10},
            { {0x1000, 0b01000111} },
            0b01010111, 0, 0, 0,
            4,
            {0, 0}
        },

        InstructionTestParameter {
            "BIT_Addressed",
            0x0D,
            0b01010101, 0, 0, 0,
            {0x0D, 0x00, 0x10},
            { {0x1000, 0b01000111} },
            0b01010111, 0, 0, 0,
            4,
            {0, 0}
        }
    ),

    [](const ::testing::TestParamInfo<InstructionTestParameter>& info) {
        return info.param.qualified_name;
    }
);
