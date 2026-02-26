#include <gtest/gtest.h>
#include "../common/fixtures.hpp"

using namespace simpsys::mos6502;

INSTANTIATE_TEST_SUITE_P(Mos6502_LOAD_STORE_TESTS, InstructionExecutionTest,
    ::testing::Values(
        // LD Tests
        InstructionTestParameters::create("LDA_Immediate", {0xA9, 0xFF})
            .Initial()
            .Expect()
                .Register(A, 0xFF)
                .Flags(N)
                .Cycles(2)
            .Build(),

        InstructionTestParameters::create("LDA_Absolute", {0xAD, 0x01, 0x10})
            .Initial()
                .Memory({{0x1001, 0x55}})
            .Expect()
                .Register(A, 0x55)
                .Cycles(4)
            .Build(),

        InstructionTestParameters::create("LDX_Immediate", {0xA2, 0xFF})
            .Initial()
            .Expect()
                .Register(X, 0xFF)
                .Flags(N)
                .Cycles(2)
            .Build(),

        InstructionTestParameters::create("LDX_Absolute", {0xAE, 0x01, 0x10})
            .Initial()
                .Memory({{0x1001, 0x55}})
            .Expect()
                .Register(X, 0x55)
                .Cycles(4)
            .Build(),

        InstructionTestParameters::create("LDY_Immediate", {0xA0, 0xFF})
            .Initial()
            .Expect()
                .Register(Y, 0xFF)
                .Flags(N)
                .Cycles(2)
            .Build(),

        InstructionTestParameters::create("LDY_Absolute", {0xAC, 0x01, 0x10})
            .Initial()
                .Memory({{0x1001, 0x55}})
            .Expect()
                .Register(Y, 0x55)
                .Cycles(4)
            .Build(),

        // ST Tests
        InstructionTestParameters::create("STA", {0x8D, 0x01, 0x10})
            .Initial()
                .Register(A, 0x20)
            .Expect()
                .Register(A, 0x20)
                .Memory({{0x1001, 0x20}})
                .Cycles(4)
            .Build(),

        InstructionTestParameters::create("STX", {0x8E, 0x01, 0x10})
            .Initial()
                .Register(X, 0x20)
            .Expect()
                .Register(X, 0x20)
                .Memory({{0x1001, 0x20}})
                .Cycles(4)
            .Build(),

        InstructionTestParameters::create("STY", {0x8C, 0x01, 0x10})
            .Initial()
                .Register(Y, 0x20)
            .Expect()
                .Register(Y, 0x20)
                .Memory({{0x1001, 0x20}})
                .Cycles(4)
            .Build()
    ),

    [](const ::testing::TestParamInfo<InstructionTestParameters>& info) {
        return info.param.qualified_name;
    }
);
