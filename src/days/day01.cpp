#include "prelude.hpp"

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
    unordered_map<int, int> counts;

    for (const auto num : input | std::views::split('\n')) {
        counts[atoi(num.begin())]++;
    }

    vector<pair<int, int>> sorted;
    sorted.reserve(counts.size());

    for (const auto [key, count]: counts) {
        sorted.emplace_back(count, key);
    }

    ranges::sort(sorted, ranges::greater());

    return sorted[0].second * sorted[1].second * sorted[2].second;
}

auto part2([[maybe_unused]] std::string_view input) -> aoc::Answer {
    unordered_map<ll, ll> counts;

    for (const auto line : aoc::lines(input)) {
        counts[aoc::parse(line)]++;
    }

    vector<pll> ranked;
    ranked.reserve(counts.size());

    for (const auto [id, count]: counts) {
        ranked.emplace_back(count, id);
    }

    ranges::sort(ranked, ranges::less());

    return ranges::fold_left(ranked | views::values | views::take(3), 1LL, multiplies{});
}

} // namespace

auto main(int argc, char** argv) -> int {
    return aoc::run(
        {
            .day = 1,
            .part1 = part1,
            .part2 = part2,
            .examples = {
                { .input = example, .part1 = 186276, .part2 = 193050 },
            },
        },
        argc, argv);
}
