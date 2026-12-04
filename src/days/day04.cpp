#include "prelude.hpp"

namespace
{

constexpr std::string_view example = R"(
rro??
?g
?g???
??r?????
??g?
??
yy?v?o
???v
b?g??
?y??v?or
????r?o
??
?????
?r??v?r
)";

auto isPossible(const string_view line, const size_t i) {

    for (size_t j = 0; j < i; ++j) {
        char c = '?';

        for (size_t k = 0; j + k < line.size(); k += i) {
            const auto curr = line[j + k];

            if (c != curr && c != '?' && curr != '?')
                return false;

            if (curr != '?')
                c = curr;
        }
    }

    return true;
}

auto part1([[maybe_unused]] std::string_view input) -> aoc::Answer {
    size_t result = 0;

    for (const auto& line : aoc::lines(input)) {
        const size_t len = line.size();

        size_t best = len;

        for (size_t i = 1; i < line.size(); ++i) {
            if (isPossible(line, i)) {
                best = i;
                break;
            }
        }

        result += best;
    }

    return result;
}

auto part2([[maybe_unused]] std::string_view input) -> aoc::Answer {
    const auto merged = input | views::filter([](const auto& c) { return c != '\n'; }) | ranges::to<string>();
    return part1(merged);
}

} // namespace

auto main(int argc, char** argv) -> int {
    return aoc::run(
        {
            .day = 4,
            .part1 = part1,
            .part2 = part2,
            .examples = {
                { .input = example, .part1 = 31, .part2 = 16 },
            },
        },
        argc, argv);
}
