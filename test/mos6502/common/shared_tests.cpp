#include "fixtures.hpp"

using namespace simpsys::mos6502;
TEST_P(InstructionTest, RegistersCyclesFlags) {
    const auto& param = GetParam();

    cpu.A() = param.initial_a;
    cpu.X() = param.initial_x;
    cpu.Y() = param.initial_y;
    cpu.Flags() = param.initial_ps;
    cpu.StackPointer() = 0x00FF;

    for (const auto& [addr, value] : param.memory_setup) {
        bus.Write(addr, value);
    }

    auto instruction = g_InstructionTable[param.opcode];
    const uint8_t cycles = instruction(cpu, param.bytes);

    EXPECT_EQ(cpu.A(),  param.expected_a);
    EXPECT_EQ(cpu.X(),  param.expected_x);
    EXPECT_EQ(cpu.Y(),  param.expected_y);
    EXPECT_EQ(cycles, param.expected_cycles);
    EXPECT_EQ(cpu.Flags(), param.flags[1]);
}

using namespace simpsys::mos6502;
TEST_P(InstructionExecutionTest, RegistersCyclesFlags) {
    const auto& param = GetParam();

    auto instruction = g_InstructionTable[param.opcode];
    const uint8_t cycles = instruction(cpu, param.bytes);

    EXPECT_EQ(cpu[A],  param.expected.registers[A]);
    EXPECT_EQ(cpu[X],  param.expected.registers[X]);
    EXPECT_EQ(cpu[Y],  param.expected.registers[Y]);
    EXPECT_EQ(cpu[SP],  param.expected.registers[SP]);
    EXPECT_EQ(cpu[PS],  param.expected.registers[PS]);
    EXPECT_EQ(cycles, param.expected.cycles);

    if (param.test_memory) {
        for (const auto& [address, data] : param.expected.memory) {
            EXPECT_EQ(data, bus.Read(address));
        }
    }
}
