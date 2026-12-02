#include "prelude.hpp"

namespace
{

constexpr std::string_view example = R"(
rybryb
)";

// roygbv
unordered_map<char, ll> points = {
    { 'r', 1 }, { 'o', 2 }, { 'y', 3 }, { 'g', 4 }, { 'b', 5 }, { 'v', 6 },
};

unordered_map<char, ll> points_sort = {
    { 'r', 1 }, { 'o', 6 }, { 'y', 5 }, { 'g', 4 }, { 'b', 3 }, { 'v', 2 },
};

auto part1([[maybe_unused]] std::string_view input) -> aoc::Answer {
    ll length = 0;
    char curr = 'r';

    for (const auto c : input) {
        if (curr == c) {
            length += 6;
        } else {
            if (points[curr] < points[c]) {
                length += points[c] - points[curr];
            } else {
                length += 6 - points[curr] + points[c];
            }
            curr = c;
        }
    }

    return length;
}

auto part2([[maybe_unused]] std::string_view input) -> aoc::Answer {
    vector<char> v;

    for (const auto c : input) {
        v.emplace_back(c);
    }

    ranges::sort(v, [](const auto& a, const auto& b) { return points_sort[a] < points_sort[b]; });

    return part1(string_view(v));
}

} // namespace

auto main(int argc, char** argv) -> int {
    return aoc::run(
        {
            .day = 2,
            .part1 = part1,
            .part2 = part2,
            .examples = {
                { .input = example, .part1 = 16, .part2 = 32 },
            },
        },
        argc, argv);
}
