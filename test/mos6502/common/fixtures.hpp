#pragma once

#include <gtest/gtest.h>
#include "mos6502/mos6502.hpp"
#include "memory.hpp"

#include <cstdint>
#include <string>

namespace simpsys::mos6502 {

struct InstructionTestParametersState {
    uint8_t registers[5] = {};
    uint8_t cycles = 0;
    uint16_t pc = 0;

    std::vector<std::pair<uint16_t, uint8_t>> memory = {{}};
};

struct InstructionTestParameters {
    std::string qualified_name;
    uint8_t opcode;
    std::vector<uint8_t> bytes;

    InstructionTestParametersState initial;
    InstructionTestParametersState expected;

    bool test_memory = false;

    class Builder;
    static Builder create(std::string name, std::vector<uint8_t> bytes);
};

class InstructionTestParameters::Builder {
public:
    explicit Builder(std::string name, std::vector<uint8_t> bytes) {
        m_Data = {};
        m_Data.qualified_name = std::move(name);
        m_Data.bytes = std::move(bytes);
        m_Data.opcode = m_Data.bytes[0];
    }

    InstructionTestParameters Build() {
        return std::move(m_Data);
    }

    Builder& Initial() {
        m_Target = &m_Data.initial;
        return *this;
    }

    Builder& Expect() {
        m_Target = &m_Data.expected;
        return *this;
    }

    Builder& Register(RegisterIndex i, uint8_t value) {
        m_Target->registers[i] = value;
        return *this;
    }

    Builder& Flags(Flags flags) {
        m_Target->registers[RegisterIndex::PS] |= flags;
        return *this;
    }

    Builder& ProgramCounter(uint16_t value) {
        m_Target->pc = value;
        return *this;
    }

    Builder& Cycles(uint16_t value) {
        m_Target->cycles = value;
        return *this;
    }

    Builder& Memory(std::vector<std::pair<uint16_t, uint8_t>> data) {
        m_Target->memory = data;

        if (m_Target == &m_Data.expected) {
            m_Data.test_memory = true;
        }

        return *this;
    }

private:
    InstructionTestParameters m_Data {};
    InstructionTestParametersState* m_Target = nullptr;
};

inline InstructionTestParameters::Builder InstructionTestParameters::create(std::string name, std::vector<uint8_t> bytes) {
    return Builder{ std::move(name), std::move(bytes) };
}

struct InstructionTestParameter {
    std::string qualified_name;
    uint8_t opcode;

    uint8_t initial_a = 0;
    uint8_t initial_x = 0;
    uint8_t initial_y = 0;
    uint8_t initial_ps = 0;

    std::vector<uint8_t> bytes;

    std::vector<std::pair<uint16_t, uint8_t>> memory_setup;

    uint8_t expected_a;
    uint8_t expected_x;
    uint8_t expected_y;
    uint8_t expected_ps;

    uint8_t expected_cycles;

    uint8_t flags[2]; // initial, expected
};

class InstructionExecutionTest : public ::testing::TestWithParam<InstructionTestParameters> {
protected:
    simpsys::Bus<uint16_t, uint8_t> bus;
    CMos6502 cpu;

    InstructionExecutionTest() : cpu(bus) {
    }

    void SetUp() override {
        const auto& param = GetParam();
        cpu[RegisterIndex::A] = param.initial.registers[A];
        cpu[RegisterIndex::X] = param.initial.registers[X];
        cpu[RegisterIndex::Y] = param.initial.registers[Y];
        cpu[RegisterIndex::PS] = param.initial.registers[PS];
        cpu[RegisterIndex::SP] = param.initial.registers[SP];

        bus.Attach({0x0000, 0xFFFF}, std::make_unique<simpsys::Ram<uint16_t>>(0xFFFF));

        for (const auto& [addr, value] : param.initial.memory) {
            bus.Write(addr, value);
        }
    }
};

class InstructionTest : public ::testing::TestWithParam<InstructionTestParameter>
{
protected:
    simpsys::Bus<uint16_t, uint8_t> bus;
    CMos6502 cpu{bus};

    void SetUp() override {
        cpu.A() = 0;
        cpu.X() = 0;
        cpu.Y() = 0;
        cpu.StackPointer() = 0;

        bus.Attach({0x0000, 0xFFFF}, std::make_unique<simpsys::Ram<uint16_t>>(0xFFFF));
    }
};

}
