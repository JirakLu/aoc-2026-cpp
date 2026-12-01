#include "aoc.hpp"

namespace {

constexpr std::string_view example = R"(
57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76
)";

auto part1([[maybe_unused]] std::string_view input) -> aoc::Answer {
    return {};
}

auto part2([[maybe_unused]] std::string_view input) -> aoc::Answer {
    return {};
}

} // namespace

auto main(int argc, char** argv) -> int {
    return aoc::run(
        {
            .day = 1,
            .part1 = part1,
            .part2 = part2,
            .examples = {
                { .input = example, .part1 = 186276, .part2 = {} },
            },
        },
        argc, argv);
}
