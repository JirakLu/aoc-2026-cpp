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
    size_t mapX = 0, mapY = 0;

    vector<vector<char>> trees;
    vector<pair<size_t, size_t>> treePoints;

    for (const auto& line : aoc::lines(input)) {
        std::vector<char> row;
        for (const auto& c : line) {
            row.emplace_back(c);

            if (c == '#')
                treePoints.emplace_back(mapX, mapY);

            mapX++;
        }
        mapY++;
        mapX = 0;
        trees.emplace_back(row);
    }

    size_t count = 0;

    for (size_t i = 0; i < treePoints.size(); ++i) {
        const auto& [x, y] = treePoints[i];

        for (size_t j = i + 1; j < treePoints.size() && treePoints[j].second == y; ++j) {
            const auto& [x1, y1] = treePoints[j];
            const size_t dx = x1 - x;

            if (x + dx >= trees.size() || y + dx >= trees.size())
                continue;

            if (trees[y + dx][x + dx] == '#' && trees[y + dx][x] == '#')
                count++;
        }
    }

    return count;
}

auto part2([[maybe_unused]] std::string_view input) -> aoc::Answer {
    size_t mapX = 0, mapY = 0;

    vector<vector<char>> trees;
    vector<pair<size_t, size_t>> treePoints;

    for (const auto& line : aoc::lines(input)) {
        std::vector<char> row;
        for (const auto& c : line) {
            row.emplace_back(c);

            if (c == '#')
                treePoints.emplace_back(mapX, mapY);

            mapX++;
        }
        mapY++;
        mapX = 0;
        trees.emplace_back(row);
    }

    size_t count = 0;

    for (size_t i = 0; i < treePoints.size(); ++i) {
        const auto& [x, y] = treePoints[i];

        for (size_t j = i + 1; j < treePoints.size(); ++j) {
            const auto& [x1, y1] = treePoints[j];

            if (x1 <= x)
                continue;

            const size_t dx = x1 - x;
            const size_t dy = y1 - y;

            if (y + dx >= trees.size() || y1 + dx >= trees.size())
                continue;
            if (x < dy || x1 < dy)
                continue;

            if (trees[y + dx][x - dy] == '#' && trees[y1 + dx][x1 - dy] == '#')
                count++;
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
