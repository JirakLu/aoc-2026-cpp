#include "prelude.hpp"

namespace
{

constexpr std::string_view example = R"(
Seed: abcde
Password start: 60
Password length: 8
)";

size_t scaleDown(size_t idx, size_t len) {
    size_t n =
        static_cast<size_t>((std::sqrt(4.0 * (2.0 * static_cast<double>(idx) - 2.0 * static_cast<double>(len)) + 1.0) - 1.0) / 2.0);

    while ((len + (n * n - n) / 2) <= idx) {
        n++;
    }
    n--;

    size_t blockStart = len + ((n - 1) * n) / 2;
    size_t positionInBlock = idx - blockStart;
    size_t newIdx = n - 1 + n - positionInBlock - 1;
    return newIdx;
}

auto part1([[maybe_unused]] std::string_view input) -> aoc::Answer {
    auto in = input | views::split('\n') | ranges::to<vector<string>>();
    auto lastToken = [](const string& line) { return (line | views::split(' ') | ranges::to<vector<string>>()).back(); };
    string seed = lastToken(in[0]);   // "abcde"
    int sta = stoi(lastToken(in[1])); // 1267
    int length = stoi(lastToken(in[2]));

    size_t len = seed.size();
    size_t start = sta - 1;
    size_t offset = length - 1;

    string res;

    for (size_t i = start; i <= start + offset; ++i) {
        size_t curr = scaleDown(i, len);

        while (curr >= seed.size()) {
            curr = scaleDown(curr, len);
        }

        res.push_back(seed[curr]);
    }

    return res;
}

auto part2([[maybe_unused]] std::string_view input) -> aoc::Answer {
    auto in = input | views::split('\n') | ranges::to<vector<string>>();
    auto lastToken = [](const string& line) { return (line | views::split(' ') | ranges::to<vector<string>>()).back(); };
    string seed = lastToken(in[0]);   // "abcde"
    int sta = stoi(lastToken(in[1])); // 1267
    int length = stoi(lastToken(in[2]));

    size_t len = seed.size();
    size_t start = sta - 1;
    start += 100000000000000;
    size_t offset = length - 1;

    string res;

    for (size_t i = start; i <= start + offset; ++i) {
        size_t curr = scaleDown(i, len);

        while (curr >= seed.size()) {
            curr = scaleDown(curr, len);
        }

        res.push_back(seed[curr]);
    }

    return res;
}

} // namespace

auto main(int argc, char** argv) -> int {
    return aoc::run(
        {
            .day = 8,
            .part1 = part1,
            .part2 = part2,
            .examples = {
                { .input = example, .part1 = "dceacbed", .part2 = "edebcaac" },
            },
        },
        argc, argv);
}
