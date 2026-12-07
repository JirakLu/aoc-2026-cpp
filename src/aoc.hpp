#pragma once

#include <algorithm>
#include <charconv>
#include <chrono>
#include <concepts>
#include <cstdint>
#include <format>
#include <fstream>
#include <iterator>
#include <optional>
#include <print>
#include <ranges>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace aoc
{

struct Answer
{
    std::string value;

    Answer() = default;
    Answer(std::integral auto number) : value { std::to_string(number) } {}
    Answer(std::string text) : value { std::move(text) } {}
    Answer(const char* text) : value { text } {}

    auto operator==(const Answer&) const -> bool = default;
};

using Solver = Answer (*)(std::string_view input);

struct Example
{
    std::string_view input;
    std::optional<Answer> part1 = {};
    std::optional<Answer> part2 = {};
};

struct Puzzle
{
    int day;
    Solver part1;
    Solver part2;
    std::vector<Example> examples = {};
};

// Drops the leading newline of `R"(\n...` example literals and the trailing newline of input files.
inline auto trim(std::string_view text) -> std::string_view {
    if (text.starts_with('\n')) {
        text.remove_prefix(1);
    }
    const auto last = text.find_last_not_of("\r\n");
    return last == std::string_view::npos ? std::string_view {} : text.substr(0, last + 1);
}

inline auto lines(std::string_view text) {
    return text | std::views::split('\n') | std::views::transform([](auto&& line) { return std::string_view { line }; });
}

template <std::integral T = std::int64_t> auto parse(std::string_view text) -> T {
    const auto fail = [&] { throw std::invalid_argument("not a number: '" + std::string(text) + "'"); };

    std::string_view digits = text;
    if (digits.starts_with('+')) {
        digits.remove_prefix(1);
        if (digits.starts_with('-') || digits.starts_with('+'))
            fail(); // reject "+-5", "++5"
    }

    T value {};
    const auto [end, error] = std::from_chars(digits.data(), digits.data() + digits.size(), value);
    if (error != std::errc {} || end != digits.data() + digits.size())
        fail();
    return value;
}

template <std::integral T = std::int64_t> auto numbers(std::string_view text) -> std::vector<T> {
    std::vector<T> result;
    const char* it = text.data();
    const char* const end = text.data() + text.size();
    while (it != end) {
        T value {};
        if (const auto [next, error] = std::from_chars(it, end, value); error == std::errc {}) {
            result.push_back(value);
            it = next;
        } else {
            ++it;
        }
    }
    return result;
}

namespace detail
{

inline auto read_file(const std::string& path) -> std::optional<std::string> {
    std::ifstream file { path, std::ios::binary };
    if (!file) {
        return std::nullopt;
    }
    return std::string { std::istreambuf_iterator<char> { file }, {} };
}

inline auto display(const Answer& answer) -> std::string_view {
    if (answer.value.empty()) {
        return "-";
    }
    return answer.value;
}

inline auto check_examples(const Puzzle& puzzle, int part) -> bool {
    const Solver solve = part == 1 ? puzzle.part1 : puzzle.part2;
    bool passed = true;
    int number = 0;
    for (const auto& example : puzzle.examples) {
        ++number;
        const auto& expected = part == 1 ? example.part1 : example.part2;
        if (!expected) {
            continue;
        }
        if (const auto actual = solve(trim(example.input)); actual == *expected) {
            std::println("  part {} example {}: ok", part, number);
        } else {
            std::println("  part {} example {}: FAIL expected {}, got {}", part, number, display(*expected), display(actual));
            passed = false;
        }
    }
    return passed;
}

inline void solve_timed(const Puzzle& puzzle, int part, std::string_view input) {
    const Solver solve = part == 1 ? puzzle.part1 : puzzle.part2;
    const auto start = std::chrono::steady_clock::now();
    const auto answer = solve(input);
    const auto elapsed = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - start);
    std::println("  part {}: {}  ({})", part, display(answer), elapsed);
}

} // namespace detail

// Checks examples for each part and, unless `--test` is passed, solves the real input for every part whose examples pass.
inline auto run(const Puzzle& puzzle, int argc, char** argv) -> int {
    const std::vector<std::string_view> args(argv + 1, argv + argc);
    const bool examples_only = std::ranges::contains(args, std::string_view { "--test" });

    std::println("Day {}", puzzle.day);

    const auto path = std::format("{}/day{:02}.txt", AOC_INPUT_DIR, puzzle.day);
    const auto input = examples_only ? std::nullopt : detail::read_file(path);
    if (!examples_only && !input) {
        std::println("  missing input {} (run `mise run new {}`)", path, puzzle.day);
    }

    bool passed = true;
    for (const int part : { 1, 2 }) {
        const bool part_passed = detail::check_examples(puzzle, part);
        passed = passed && part_passed;
        if (part_passed && input) {
            detail::solve_timed(puzzle, part, trim(*input));
        }
    }
    return passed && (examples_only || input) ? 0 : 1;
}

} // namespace aoc
