#include "sm83_tests.hpp"

namespace gb::tests {

INSTANTIATE_TEST_SUITE_P(
    LDRR,
    SM83Test,
    ::testing::ValuesIn(LoadTestFiles({
        "./test/data/40.json",
        "./test/data/41.json",
        "./test/data/42.json",
        "./test/data/43.json",
        "./test/data/44.json",
        "./test/data/45.json",
        "./test/data/47.json",

        "./test/data/48.json",
        "./test/data/49.json",
        "./test/data/4a.json",
        "./test/data/4b.json",
        "./test/data/4c.json",
        "./test/data/4d.json",
        "./test/data/4f.json",

        "./test/data/50.json",
        "./test/data/51.json",
        "./test/data/52.json",
        "./test/data/53.json",
        "./test/data/54.json",
        "./test/data/55.json",
        "./test/data/57.json",

        "./test/data/58.json",
        "./test/data/59.json",
        "./test/data/5a.json",
        "./test/data/5b.json",
        "./test/data/5c.json",
        "./test/data/5d.json",
        "./test/data/5f.json",

        "./test/data/60.json",
        "./test/data/61.json",
        "./test/data/62.json",
        "./test/data/63.json",
        "./test/data/64.json",
        "./test/data/65.json",
        "./test/data/67.json",

        "./test/data/68.json",
        "./test/data/69.json",
        "./test/data/6a.json",
        "./test/data/6b.json",
        "./test/data/6c.json",
        "./test/data/6d.json",
        "./test/data/6f.json",

        "./test/data/78.json",
        "./test/data/79.json",
        "./test/data/7a.json",
        "./test/data/7b.json",
        "./test/data/7c.json",
        "./test/data/7d.json",
        "./test/data/7f.json"
    })),
    [](const ::testing::TestParamInfo<SM83TestParameter>& info) {
        return info.param.name + "_" + std::to_string(info.index);
    }
);

INSTANTIATE_TEST_SUITE_P(
    LDRN,
    SM83Test,
    ::testing::ValuesIn(LoadTestFiles({
        "./test/data/0e.json"
    })),
    [](const ::testing::TestParamInfo<SM83TestParameter>& info) {
        return info.param.name + "_" + std::to_string(info.index);
    }
);

INSTANTIATE_TEST_SUITE_P(
    LDRRNN,
    SM83Test,
    ::testing::ValuesIn(LoadTestFiles({
        "./test/data/01.json"
    })),
    [](const ::testing::TestParamInfo<SM83TestParameter>& info) {
        return info.param.name + "_" + std::to_string(info.index);
    }
);

INSTANTIATE_TEST_SUITE_P(
    LDRFA,
    SM83Test,
    ::testing::ValuesIn(LoadTestFiles({
        "./test/data/0a.json",
        "./test/data/1a.json"
    })),
    [](const ::testing::TestParamInfo<SM83TestParameter>& info) {
        return info.param.name + "_" + std::to_string(info.index);
    }
);

INSTANTIATE_TEST_SUITE_P(
    LDR2A,
    SM83Test,
    ::testing::ValuesIn(LoadTestFiles({
        "./test/data/02.json",
        "./test/data/12.json"
    })),
    [](const ::testing::TestParamInfo<SM83TestParameter>& info) {
        return info.param.name + "_" + std::to_string(info.index);
    }
);

}
