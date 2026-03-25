#pragma once

#include <gtest/gtest.h>

#include <array>
#include <charconv>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>
#include <random>
#include <string>
#include <string_view>
#include <unordered_map>

#include "sm83.hpp"
#include "sm83_instruction_table.inl"

namespace gb::tests {

#ifndef SM83_TEST_SAMPLES
#define SM83_TEST_SAMPLES 100
#endif  // #ifndef SM83_TEST_SAMPLES

enum class CycleOperation {
    R,
    W
};

struct SM83CycleRecord {
    uint16_t address;
    uint8_t data;
    CycleOperation operation;
};

struct SM83SystemState {
    SM83::RegisterFile registers;
    std::unordered_map<uint16_t, uint8_t> memory;
};

struct SM83TestParameter {
    std::string name;
    SM83SystemState initial;
    SM83SystemState expected;
    uint8_t cycles;

    std::vector<SM83CycleRecord> operations;
    static SM83TestParameter FromJson(const nlohmann::json& j);
};

static SM83SystemState MakeState(nlohmann::json j, const std::string_view s) {
    SM83SystemState state{};
    state.registers.pc = j[s]["pc"];
    state.registers.sp = j[s]["sp"];
    state.registers.a = j[s]["a"];
    state.registers.f = j[s]["f"];
    state.registers.b = j[s]["b"];
    state.registers.c = j[s]["c"];
    state.registers.d = j[s]["d"];
    state.registers.e = j[s]["e"];
    state.registers.h = j[s]["h"];
    state.registers.l = j[s]["l"];

    for (const auto& entry : j[s]["ram"]) {
        auto [address, data] = entry.get<std::array<uint16_t, 2>>();
        state.memory[address] = static_cast<uint8_t>(data);
    }

    return state;
}

inline SM83TestParameter SM83TestParameter::FromJson(const nlohmann::json& j) {
    SM83TestParameter parameter{};

    const uint8_t instruction = std::stoul(j["name"].get<std::string>().substr(0, 2), nullptr, 16);
    parameter.name = InstructionNames.at(instruction);

    parameter.initial = MakeState(j, "initial");
    parameter.expected = MakeState(j, "final");

    // TODO: cycle accuracy...
    for (const auto& entry : j["cycles"]) {
        uint16_t address = entry[0].get<uint16_t>();
        uint8_t data = entry[1].get<uint8_t>();
        CycleOperation operation = (entry[2].get<std::string>() == "read") ? CycleOperation::R : CycleOperation::W;
        parameter.operations.push_back({address, data, operation});
    }

    return parameter;
}

template <typename TAddress>
class MockMemory : public simpsys::IDevice<TAddress> {
   public:
    struct AccessRecord {
        TAddress address;
        CycleOperation action;
        uint8_t value;
    };

    MockMemory() {
    }

    MockMemory(const std::unordered_map<TAddress, uint8_t> memory) : m_Memory(memory) {
    }

    uint8_t ReadByte(const TAddress address) override {
        m_MemoryAccessRecord.push_back({address, CycleOperation::R, m_Memory[address]});
        return m_Memory[address];
    }

    void WriteByte(const TAddress address, const uint8_t value) override {
        m_MemoryAccessRecord.push_back({address, CycleOperation::W, value});
        m_Memory[address] = value;
    }

    std::unordered_map<TAddress, uint8_t> Memory() {
        return m_Memory;
    }

    std::vector<AccessRecord> Cycles() {
        return m_MemoryAccessRecord;
    }

   private:
    std::vector<AccessRecord> m_MemoryAccessRecord;
    std::unordered_map<TAddress, uint8_t> m_Memory;
};

class SM83Test : public ::testing::TestWithParam<SM83TestParameter> {
   protected:
    std::shared_ptr<simpsys::Bus<uint16_t, uint8_t>> m_Bus;
    std::shared_ptr<MockMemory<uint16_t>> m_Memory;
    gb::SM83 m_CPU;

    SM83Test() : m_Bus(std::make_shared<simpsys::Bus<uint16_t, uint8_t>>()), m_CPU(m_Bus), m_Memory() {
    }

    void SetUp() override {
        const auto& param = GetParam();
        m_Memory = std::make_shared<MockMemory<uint16_t>>(param.initial.memory);
        m_Bus->Attach({0x0000, 0xFFFF}, m_Memory);
        m_CPU.R() = param.initial.registers;
    }
};

TEST_P(SM83Test, Cycle) {
    const auto& param = GetParam();

    // pretend we had an initial fetch cycle, which would really be executed in the last M-Cycle of the prior instruction
    m_CPU.FetchCycle(m_CPU.R().pc - 1);
    m_CPU.Cycle();

    // Test 1: compare registers...
    EXPECT_EQ(m_CPU.R().a, param.expected.registers.a) << "accumulator register";
    EXPECT_EQ(m_CPU.R().f, param.expected.registers.f) << "flags register";
    EXPECT_EQ(m_CPU.R().b, param.expected.registers.b) << "b register";
    EXPECT_EQ(m_CPU.R().c, param.expected.registers.c) << "c register";
    EXPECT_EQ(m_CPU.R().d, param.expected.registers.d) << "d register";
    EXPECT_EQ(m_CPU.R().e, param.expected.registers.e) << "e register";
    EXPECT_EQ(m_CPU.R().h, param.expected.registers.h) << "h register";
    EXPECT_EQ(m_CPU.R().l, param.expected.registers.l) << "l register";

    EXPECT_EQ(m_CPU.R().af, param.expected.registers.af);
    EXPECT_EQ(m_CPU.R().bc, param.expected.registers.bc);
    EXPECT_EQ(m_CPU.R().de, param.expected.registers.de);
    EXPECT_EQ(m_CPU.R().hl, param.expected.registers.hl);

    EXPECT_EQ(m_CPU.R().pc, param.expected.registers.pc) << "program counter register";
    EXPECT_EQ(m_CPU.R().sp, param.expected.registers.sp) << "stack pointer register";

    // Test 2: compare memory...
    for (const auto& [address, data] : param.expected.memory) {
        EXPECT_EQ(data, m_Memory->Memory()[address]);
    }

    // Test 3: compare read / write cycles...
    // Ignore the first memory operation, as it is always the setup fetch cycle.
    EXPECT_EQ(param.operations.size(), m_Memory->Cycles().size() - 1);
    if (param.operations.size() == m_Memory->Cycles().size() - 1) {
        for (std::size_t i = 0; i < param.operations.size(); i++) {
            const auto& [address, data, operation] = param.operations.at(i);
            const auto cycle = m_Memory->Cycles().at(i + 1);
            EXPECT_EQ(cycle.action, operation);
            EXPECT_EQ(cycle.address, address);
            EXPECT_EQ(cycle.value, data);
        }
    }
}

inline std::vector<SM83TestParameter> LoadTestFiles(std::vector<std::string> paths) {
    std::vector<SM83TestParameter> result;
    result.reserve(SM83_TEST_SAMPLES * paths.size());

    for (const auto& path : paths) {
        std::ifstream file(path);
        if (!file.is_open()) {
            std::cerr << "Failed to open: " << path << std::endl;
        }

        std::string line;
        std::getline(file, line);  // first line is array subscript [

        // parse until we hit a line with two spaces and }, => "  },"
        std::string entry = "";
        std::size_t i = 0;
        while (i <= SM83_TEST_SAMPLES) {
            if (file.peek() == EOF) {
                break;
            }

            std::getline(file, line);  // first line is array subscript [
            entry += line;

            if (line == "  },") {
                result.push_back(
                    SM83TestParameter::FromJson(nlohmann::json::parse(entry.substr(0, entry.length() - 1))));
                i++;
                entry = "";
            }
        }
    }

    return result;
}

};  // namespace gb::tests
