#include <gtest/gtest.h>
#include "../common/fixtures.hpp"

using namespace simpsys::mos6502;

/**
 * @brief Use LDA for Modes Absolute, AbsoluteIndexedX, AbsoluteIndexedY, ZeroPage, ZeroPageIndexedX, IndexedIndirect, IndirectIndexed
 *
 */
INSTANTIATE_TEST_SUITE_P(Mos6502_LOAD_STORE_TESTS, InstructionExecutionTest,
    ::testing::Values(
        InstructionTestParameters::create("Absolute", {0xAD, 0x01, 0x10})
            .Initial()
                .Memory({{0x1001, 0x55}})
            .Expect()
                .Register(A, 0x55)
                .Cycles(4)
            .Build(),

        InstructionTestParameters::create("ZeroPage", {0xA5, 0x10})
            .Initial()
                .Memory({{0x0010, 0x55}})
            .Expect()
                .Register(A, 0x55)
                .Cycles(3)
            .Build(),

        InstructionTestParameters::create("ZeroPageIndexedX", {0xB5, 0x10})
            .Initial()
                .Register(X, 0x03)
                .Memory({{0x0013, 0x55}})
            .Expect()
                .Register(A, 0x55)
                .Register(X, 0x03)
                .Cycles(4)
            .Build(),

        InstructionTestParameters::create("AbsoluteIndexedX", {0xBD, 0x10, 0x10})
            .Initial()
                .Register(X, 0x03)
                .Memory({{0x1013, 0x55}})
            .Expect()
                .Register(A, 0x55)
                .Register(X, 0x03)
                .Cycles(4)
            .Build(),

        InstructionTestParameters::create("AbsoluteIndexedY", {0xB9, 0x10, 0x10})
            .Initial()
                .Register(Y, 0x03)
                .Memory({{0x1013, 0x55}})
            .Expect()
                .Register(A, 0x55)
                .Register(Y, 0x03)
                .Cycles(4)
            .Build(),

        InstructionTestParameters::create("AbsoluteIndexedXPageCrossed", {0xBD, 0xFF, 0x10})
            .Initial()
                .Register(X, 0x01)
                .Memory({{0x1100, 0x55}})
            .Expect()
                .Register(A, 0x55)
                .Register(X, 0x01)
                .Cycles(5)
            .Build(),

        InstructionTestParameters::create("AbsoluteIndexedYPageCrossed", {0xB9, 0xFF, 0x10})
            .Initial()
                .Register(Y, 0x01)
                .Memory({{0x1100, 0x55}})
            .Expect()
                .Register(A, 0x55)
                .Register(Y, 0x01)
                .Cycles(5)
            .Build(),

        InstructionTestParameters::create("IndexedIndirect", {0xA1, 0x09})
            .Initial()
                .Register(X, 0x01)
                .Memory({{0x0A, 0x10}, {0x0B, 0x12}, {0x1210, 0xFF}})
            .Expect()
                .Register(A, 0xFF)
                .Register(X, 0x01)
                .Cycles(6)
                .Flags(N)
            .Build(),

        InstructionTestParameters::create("IndirectIndexed", {0xB1, 0x0A})
            .Initial()
                .Register(Y, 0x01)
                .Memory({{0x0A, 0x10}, {0x0B, 0x10}, {0x1011, 0xFF}})
            .Expect()
                .Register(A, 0xFF)
                .Register(Y, 0x01)
                .Cycles(5)
                .Flags(N)
            .Build(),

        InstructionTestParameters::create("IndirectIndexedPageCrossed", {0xB1, 0x0A})
            .Initial()
                .Register(Y, 0x20)
                .Memory({{0x0A, 0xF0}, {0x0B, 0x20}, {0x2110, 0xFF}})
            .Expect()
                .Register(A, 0xFF)
                .Register(Y, 0x20)
                .Cycles(6)
                .Flags(N)
            .Build()
    ),

    [](const ::testing::TestParamInfo<InstructionTestParameters>& info) {
        return info.param.qualified_name;
    }
);
