#include <gtest/gtest.h>
#include "../common/fixtures.hpp"

using namespace simpsys::mos6502;

INSTANTIATE_TEST_SUITE_P(Mos6502_INC_DEC_TESTS, InstructionExecutionTest,
    ::testing::Values(
        InstructionTestParameters::create("DEC", {0xCE, 0x01, 0x10})
            .Initial()
                .Memory({{0x1001, 0x01}})
            .Expect()
                .Memory({{0x1001, 0x00}})
                .Flags(Z)
                .Cycles(6)
            .Build(),

        InstructionTestParameters::create("DEC_Underflow", {0xCE, 0x01, 0x10})
            .Initial()
                .Memory({{0x1001, 0x00}})
            .Expect()
                .Memory({{0x1001, 0xFF}})
                .Flags(N)
                .Cycles(6)
            .Build(),

        InstructionTestParameters::create("DEX", {0xCA})
            .Initial()
                .Register(X, 0x01)
            .Expect()
                .Register(X, 0x00)
                .Flags(Z)
                .Cycles(2)
            .Build(),

        InstructionTestParameters::create("DEX_Underflow", {0xCA})
            .Initial()
                .Register(X, 0x00)
            .Expect()
                .Register(X, 0xFF)
                .Flags(N)
                .Cycles(2)
            .Build(),

        InstructionTestParameters::create("DEY", {0x88})
            .Initial()
                .Register(Y, 0x01)
            .Expect()
                .Register(Y, 0x00)
                .Flags(Z)
                .Cycles(2)
            .Build(),

        InstructionTestParameters::create("DEY_Underflow", {0x88})
            .Initial()
                .Register(Y, 0x00)
            .Expect()
                .Register(Y, 0xFF)
                .Flags(N)
                .Cycles(2)
            .Build(),

        InstructionTestParameters::create("INC", {0xEE, 0x01, 0x10})
            .Initial()
                .Memory({{0x1001, 0x00}})
                .Flags(Z)
            .Expect()
                .Memory({{0x1001, 0x01}})
                .Cycles(6)
            .Build(),

        InstructionTestParameters::create("INC_Overflow", {0xEE, 0x01, 0x10})
            .Initial()
                .Memory({{0x1001, 0xFF}})
                .Flags(N)
            .Expect()
                .Memory({{0x1001, 0x00}})
                .Flags(Z)
                .Cycles(6)
            .Build(),

        InstructionTestParameters::create("INX", {0xE8})
            .Initial()
                .Register(X, 0x00)
                .Flags(Z)
            .Expect()
                .Register(X, 0x01)
                .Cycles(2)
            .Build(),

        InstructionTestParameters::create("INX_Overflow", {0xE8})
            .Initial()
                .Register(X, 0xFF)
                .Flags(N)
            .Expect()
                .Register(X, 0x00)
                .Flags(Z)
                .Cycles(2)
            .Build(),

        InstructionTestParameters::create("INY", {0xC8})
            .Initial()
                .Register(Y, 0x00)
                .Flags(Z)
            .Expect()
                .Register(Y, 0x01)
                .Cycles(2)
            .Build(),

        InstructionTestParameters::create("INY_Overflow", {0xC8})
            .Initial()
                .Register(Y, 0xFF)
                .Flags(N)
            .Expect()
                .Register(Y, 0x00)
                .Flags(Z)
                .Cycles(2)
            .Build()
    ),

    [](const ::testing::TestParamInfo<InstructionTestParameters>& info) {
        return info.param.qualified_name;
    }
);
