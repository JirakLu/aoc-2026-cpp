#include "prelude.hpp"

namespace
{

constexpr std::string_view example = R"(
###################
#@#...#@....#@....#
#.#.#.#.###.#.#####
#...#.#.#.#.#.#...#
#.#####.#.#.#.#.#.#
#....S#...#S#...#S#
###################

#########################
#@..#.#@....#@..#.#@....#
#.###.#.#####.#.#.#####.#
#.....#.#...#.#.#.#.#...#
#####.#.#.###.###.#.#.###
#....S#....S#....S#....S#
#########################

#########################
#@..#...#@....#.#@......#
#.#.#.#.#.#####.#.#.#####
#.#...#.#.#.....#.#.....#
#.#######.#.###.#.#####.#
#...#...#.#...#.#.#...#.#
#.#.#.###.###.#.#.###.#.#
#.#....S#.....#S#...#..S#
#########################
)";

using Grid = vector<string_view>;
using Point = pair<size_t, size_t>;

size_t solveMaze(const Grid& grid, const Point& start) {
    queue<pair<Point, size_t>> q;
    q.emplace(start, 0);
    set<Point> v;

    while (!q.empty()) {
        const auto curr = q.front();
        q.pop();

        for (const auto& dir : DIRECTIONS) {
            const Point newP = { curr.first.first + dir.first, curr.first.second + dir.second };
            if (v.contains(newP))
                continue;
            const auto c = grid[newP.second][newP.first];

            if (c == 'S') {
                return curr.second + 1;
            }

            if (c == '.') {
                q.emplace(newP, curr.second + 1);
            }
            v.insert(curr.first);
        }
    }

    return 0;
}

size_t solveMazeV2(const Grid& grid, const vector<vector<int>>& metric, const vector<Point>& starts, const vector<Point>& ends) {
    map<vector<Point>, int> dist;
    priority_queue<pair<int, vector<Point>>> pq;
    dist[starts] = 0;
    pq.emplace(0, starts);

    while (!pq.empty()) {
        auto [d, curr] = pq.top();
        pq.pop();

        bool isEnd = true;
        for (const auto& [x, y] : curr) {
            if (grid[y][x] != 'S')
                isEnd = false;
        }

        if (isEnd)
            break;

        for (const auto& dir : DIRECTIONS) {
            vector<Point> newP;

            size_t m = 0;

            bool moved = false;

            for (const auto& p : curr) {
                auto pp = Point { p.first + dir.first, p.second + dir.second };
                if (grid[pp.second][pp.first] == '#') {
                    pp.first -= dir.first;
                    pp.second -= dir.second;
                } else {
                    moved = true;
                }
                newP.emplace_back(pp);
                m += metric[p.second + dir.second][p.first + dir.first];
            }

            if (!moved)
                continue;

            if (dist[newP] != 0)
                continue;
            // if (dist[newP] == 0) {
            // dist[newP] = numeric_limits<int>::max();
            //}

            // if (dist[newP] > dist[curr] + 1) {
            dist[newP] = dist[curr] + 1;
            pq.emplace(m, newP);
            //}
        }
    }

    return dist[ends];
}

size_t parseMaze(const Grid& grid) {
    vector<Point> starts;

    for (size_t y = 0; y < grid.size(); ++y) {
        for (size_t x = 0; x < grid[0].size(); ++x) {
            const auto& curr = grid[y][x];
            if (curr == '@') {
                starts.emplace_back(x, y);
            }
        }
    }

    size_t total = 0;

    for (const auto& start : starts) {
        total += solveMaze(grid, start);
    }

    return total;
}

vector<vector<int>> distances(const Grid& grid, const vector<Point>& starts) {
    vector<vector<int>> dist = vector(grid.size(), vector(grid[0].size(), -1));

    for (const auto& s : starts) {
        queue<Point> q;
        dist[s.second][s.first] = 0;
        q.push(s);

        while (!q.empty()) {
            const auto curr = q.front();
            q.pop();
            for (const auto& dir : DIRECTIONS) {
                const Point newP = { curr.first + dir.first, curr.second + dir.second };

                if (grid[newP.second][newP.first] != '.' && grid[newP.second][newP.first] != '@')
                    continue;

                if (dist[newP.second][newP.first] != -1)
                    continue;

                dist[newP.second][newP.first] = dist[curr.second][curr.first] + 1;
                q.push(newP);
            }
        }
    }

    return dist;
}

size_t parseMazeV2(const Grid& grid) {
    vector<Point> starts;
    vector<Point> ends;

    for (size_t y = 0; y < grid.size(); ++y) {
        for (size_t x = 0; x < grid[0].size(); ++x) {
            const auto& curr = grid[y][x];
            if (curr == '@') {
                starts.emplace_back(x, y);
            } else if (curr == 'S') {
                ends.emplace_back(x, y);
            }
        }
    }

    auto dist = distances(grid, ends);

    size_t total = solveMazeV2(grid, dist, starts, ends);
    cout << total << endl;
    return total;
}

auto part1([[maybe_unused]] std::string_view input) -> aoc::Answer {
    size_t total = 1;

    for (auto block : input | std::views::split("\n\n"sv)) {
        Grid grid;
        for (auto line : block | std::views::split('\n'))
            if (!line.empty())
                grid.emplace_back(line.begin(), line.end());
        total *= parseMaze(grid);
    }

    return total;
}

auto part2([[maybe_unused]] std::string_view input) -> aoc::Answer {
    size_t total = 1;

    for (auto block : input | std::views::split("\n\n"sv)) {
        Grid grid;
        for (auto line : block | std::views::split('\n'))
            if (!line.empty())
                grid.emplace_back(line.begin(), line.end());
        total *= parseMazeV2(grid);
    }

    return total;
}

} // namespace

auto main(int argc, char** argv) -> int {
    return aoc::run(
        {
            .day = 10,
            .part1 = part1,
            .part2 = part2,
            .examples = {
                { .input = example, .part1 = 48384, .part2 = 11424 },
            },
        },
        argc, argv);
}
