#include <gtest/gtest.h>
#include "common/fixtures.hpp"

using namespace simpsys::mos6502;

INSTANTIATE_TEST_SUITE_P(
    Mos6502_ASL,
    InstructionTest,
    ::testing::Values(
        InstructionTestParameter {
            "Accumulator",
            0x0A,
            0b11000001, 0, 0, 0,
            {0x29},
            {},
            0b10000010, 0, 0, 0,
            2,
            {0, Flags::N | Flags::C}
        },

        InstructionTestParameter {
            "Addressed",
            0x0E,
            0, 0, 0, 0,
            {0x0E, 0x00, 0x10},
            { {0x1000, 0b10000001} },
            0, 0, 0, 0,
            6,
            {0, Flags::C}
        }
    ),

    [](const ::testing::TestParamInfo<InstructionTestParameter>& info) {
        return info.param.qualified_name;
    }
);
