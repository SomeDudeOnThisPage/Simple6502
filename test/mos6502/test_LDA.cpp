#include <gtest/gtest.h>
#include "common/fixtures.hpp"

using namespace simpsys::mos6502;

INSTANTIATE_TEST_SUITE_P(
    Mos6502_LDA,
    InstructionTest,
    ::testing::Values(
        InstructionTestParameter {
            "Immediate",
            0xA9,
            0, 0, 0, 0,
            {0xA9, 0xFF},
            {},
            0xFF, 0, 0, 0,
            2,
            {0, simpsys::mos6502::Flags::N}
        },

        InstructionTestParameter {
            "ZeroPage",
            0xA5,
            0, 0, 0, 0,
            {0xA5, 0x10},
            { {0x0010, 0x55} },
            0x55, 0, 0, 0,
            3,
            {0, 0}
        },

        InstructionTestParameter {
            "ZeroPageIndexedX",
            0xB5,
            0, 0x03, 0, 0,
            {0xB5, 0x10},
            { {0x0013, 0x55} },
            0x55, 0x03, 0, 0,
            4,
            {0, 0}
        },

        InstructionTestParameter {
            "AbsoluteIndexedX",
            0xBD,
            0, 0x03, 0, 0,
            {0xBD, 0x10, 0x10},
            { {0x1013, 0x55} },
            0x55, 0x03, 0, 0,
            4,
            {0, 0}
        },

        InstructionTestParameter {
            "AbsoluteIndexedX_PageCrossed",
            0xBD,
            0, 0x01, 0, 0,
            {0xBD, 0xFF, 0x10},
            { {0x1100, 0x55} },
            0x55, 0x01, 0, 0,
            5,
            {0, 0}
        },

        InstructionTestParameter {
            "IndexedIndirect",
            0xA1,
            0, 0x01, 0, 0,
            {0xA1, 0x09},
            { {0x0A, 0x10}, {0x0B, 0x12}, {0x1210, 0xFF} },
            0xFF, 0x01, 0, 0,
            6,
            {0, simpsys::mos6502::Flags::N}
        },

        InstructionTestParameter {
            "IndirectIndexed",
            0xB1,
            0, 0, 0x01, 0,
            {0xB1, 0x0A}, // lo = 0x10@0x0A + 0x01@Y = 0x11
            { {0x0A, 0x10}, {0x0B, 0x10}, {0x1011, 0xFF} },
            0xFF, 0, 0x01, 0,
            5,
            {0, simpsys::mos6502::Flags::N}
        },

        InstructionTestParameter {
            "IndirectIndexedPageCrossed",
            0xB1,
            0, 0, 0x20, 0,
            {0xB1, 0x0A}, // lo = 0xFF@0x0A + 0x01@Y = 0x00C1
            { {0x0A, 0xF0}, {0x0B, 0x20}, {0x2110, 0xFF} },
            0xFF, 0, 0x20, 0,
            6,
            {0, simpsys::mos6502::Flags::N}
        }
    ),

    [](const ::testing::TestParamInfo<InstructionTestParameter>& info) {
        return info.param.qualified_name;
    }
);
