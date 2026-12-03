#include "prelude.hpp"

namespace
{

constexpr std::string_view example = R"(
#.###
.##.#
##.##
.#.#.
.##.#
)";

auto part1([[maybe_unused]] std::string_view input) -> aoc::Answer {
    std::vector<std::vector<char>> grid;

    for (const auto line : aoc::lines(input)) {
        std::vector<char> row;
        for (const auto& c : line) {
            row.push_back(c);
        }
        grid.push_back(row);
    }

    size_t count = 0;

    for (size_t x = 0; x < grid.size(); ++x) {
        for (size_t y = 0; y < grid.size(); ++y) {
            size_t x1 = x + 1, y1 = y + 1;

            char topLeft = grid[x][y];

            while (x1 < grid.size() && y1 < grid.size()) {
                char bottomRight = grid[x1][y1];
                char bottomLeft = grid[x][y1];
                char topRight = grid[x1][y];

                if (topLeft == '#' && topRight == '#' && bottomLeft == '#' && bottomRight == '#') {
                    count++;
                }

                x1++;
                y1++;
            }
        }
    }

    return count;
}

auto part2([[maybe_unused]] std::string_view input) -> aoc::Answer {
    std::vector<std::vector<char>> grid;

    for (const auto line : aoc::lines(input)) {
        std::vector<char> row;
        for (const auto& c : line) {
            row.push_back(c);
        }
        grid.push_back(row);
    }

    size_t count = 0;

    for (size_t x = 0; x < grid.size(); ++x) {
        for (size_t y = 0; y < grid.size(); ++y) {
            char topLeft = grid[x][y];

            for (size_t x1 = x + 1; x1 < grid.size(); ++x1) {
                for (size_t y1 = y; y1 < grid.size(); ++y1) {
                    const auto xDiff = x1 - x;
                    const auto yDiff = y1 - y;

                    if (x1 < yDiff || x < yDiff)
                        continue;
                    if (y1 + xDiff >= grid.size() || y + xDiff >= grid.size())
                        continue;

                    const auto topRight = grid[x1][y1];
                    const auto bottomRight = grid[x1 - yDiff][y1 + xDiff];
                    const auto bottomLeft = grid[x - yDiff][y + xDiff];

                    if (topLeft == '#' && topRight == '#' && bottomLeft == '#' && bottomRight == '#') {
                        count++;
                    }
                }
            }
        }
    }

    return count;
}

} // namespace

auto main(int argc, char** argv) -> int {
    return aoc::run(
        {
            .day = 3,
            .part1 = part1,
            .part2 = part2,
            .examples = {
                { .input = example, .part1 = 1, .part2 = 5 },
            },
        },
        argc, argv);
}
