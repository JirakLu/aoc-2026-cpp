#include "prelude.hpp"

namespace
{

constexpr std::string_view example = R"(
32-7,18
7-45,39
45-12,3
12-28,47
28-1,15
1-36,24
36-9
18-39,41
39-3,14
3-47,30
47-15,6
15-24,49
24-9,21
9-33
41-14,5
14-30,26
30-6,43
6-49,19
49-21,11
21-33,37
33-2
5-26,29
26-43,48
43-19,8
19-11,35
11-37,16
37-2,44
2-23
29-48,46
48-8,13
8-35,31
35-16,4
16-44,40
44-23,22
23-17
46-13,10
13-31,34
31-4,20
4-40,42
40-22,25
22-17,38
17-27
10-34
34-20
20-42
42-25
25-38
38-27
)";

void bfs(const unordered_map<int, unordered_set<int>>& g, unordered_set<int>& v, int start, size_t distance) {
    queue<int> s;
    s.push(start);
    unordered_set<int> visited;
    unordered_set<int> pushed;
    pushed.insert(start);

    size_t currDistance = 0;

    while (!s.empty()) {
        if (currDistance == (distance * (distance + 1) / 2)) {
            unordered_set<int> data;

            while (!s.empty()) {
                data.insert(s.front());
                s.pop();
            }

            if (v.empty()) {
                v = data;
            } else {
                std::erase_if(v, [&](const auto& x) { return !data.contains(x); });
            }

            return;
        }

        const int curr = s.front();
        s.pop();

        for (const auto& n : g.at(curr)) {
            if (visited.contains(n) || pushed.contains(n))
                continue;

            s.push(n);
            pushed.insert(n);
        }

        visited.insert(curr);
        currDistance++;
    }
}

void bfsV2(const unordered_map<int, unordered_set<int>>& g, unordered_set<int>& v, int start, size_t distance) {
    queue<int> s;
    s.push(start);
    unordered_set<int> visited;
    unordered_set<int> pushed;
    pushed.insert(start);

    size_t currDistance = 0;

    while (!s.empty()) {
        // if (currDistance == (distance * (distance + 1) / 2)) {
        //     unordered_set<int> data;
        //
        //     while (!s.empty()) {
        //         data.insert(s.front());
        //         s.pop();
        //     }
        //
        //     if (v.empty()) {
        //         v = data;
        //     } else {
        //         std::erase_if(v, [&](const auto& x) { return !data.contains(x); });
        //     }
        //
        //     return;
        // }

        const int curr = s.front();
        s.pop();

        if (curr == 3) {
            cout << currDistance << endl;
            return;
        }

        for (const auto& n : g.at(curr)) {
            if (visited.contains(n) || pushed.contains(n))
                continue;

            s.push(n);
            pushed.insert(n);
        }

        visited.insert(curr);
        currDistance++;
    }
}

auto part1([[maybe_unused]] std::string_view input) -> aoc::Answer {
    unordered_map<int, unordered_set<int>> g;

    for (const auto& line : aoc::lines(input)) {
        auto pos = line.find('-');
        auto left = aoc::parse<int>(line.substr(0, pos));

        auto right = line.substr(pos + 1) | views::split(',') |
                     views::transform([](auto part) { return aoc::parse<int>(string_view(part)); });

        for (auto value : right) {
            g[left].insert(value);
            g[value].insert(left);
        }
    }

    size_t size = sqrt(g.size());

    unordered_set<int> v;

    for (const auto& [key, value] : g) {
        if (value.size() == 2) {
            bfs(g, v, key, size - 1);

            if (v.size() == 1)
                return *v.begin();
        }
    }

    return -1;
}

auto part2([[maybe_unused]] std::string_view input) -> aoc::Answer {
    unordered_map<int, unordered_set<int>> g;

    for (const auto& line : aoc::lines(input)) {
        auto pos = line.find('-');
        auto left = aoc::parse<int>(line.substr(0, pos));

        auto right = line.substr(pos + 1) | views::split(',') |
                     views::transform([](auto part) { return aoc::parse<int>(string_view(part)); });

        for (auto value : right) {
            g[left].insert(value);
            g[value].insert(left);
        }
    }

    size_t size = sqrt(g.size());

    unordered_set<int> v;

    for (const auto& [key, value] : g) {
        if (value.size() == 2) {
            bfsV2(g, v, key, size - 1);
        }
    }

    return -1;
}

} // namespace

auto main(int argc, char** argv) -> int {
    return aoc::run(
        {
            .day = 6,
            .part1 = part1,
            .part2 = part2,
            .examples = {
                { .input = example, .part1 = 19, .part2 = {} },
            },
        },
        argc, argv);
}
