#include "prelude.hpp"

namespace
{

constexpr std::string_view example = R"(
A is at 10606,13707
B is +17,-161 from A
C is -91,+60 from D
E is at 10379,13888
G is +0,-0 from H
SHOVEL is between F and C
F is at 9960,13817
D is between E and B
)";

using Id = string;

pii operator+(const pii& a, const pii& b) { return { a.first + b.first, a.second + b.second }; }
pii operator-(const pii& a, const pii& b) { return { a.first - b.first, a.second - b.second }; }
pii operator/(const pii& a, const int& b) { return { a.first / b, a.second / b }; }

pii parse(string_view in) {
    auto s = in | views::split(',') | ranges::to<vector<string>>();
    return { aoc::parse(s[0]), aoc::parse(s[1]) };
}

struct Direct
{
    pii m_Cords;
    pii eval() const { return m_Cords; }
    bool isRdy() const { return true; }
};

struct Offset
{
    pii m_Offset;
    Id m_From;
    pii eval() const;
    bool isRdy() const;
};

struct Between
{
    Id m_A;
    Id m_B;
    pii eval() const;
    bool isRdy() const;
};

struct BetweenSideLeft
{
    Id m_A;
    Id m_B;
    pii eval() const;
    bool isRdy() const;
};

struct BetweenSideRight
{
    Id m_A;
    Id m_B;
    pii eval() const;
    bool isRdy() const;
};

unordered_map<Id, variant<Direct, Offset, Between, BetweenSideLeft, BetweenSideRight>> g;
unordered_map<Id, pii> c;

pii eval(const Id& id) {
    if (auto it = c.find(id); it != c.end())
        return it->second;

    pii r = visit([](const auto& o) { return o.eval(); }, g.at(id));
    c.emplace(id, r);
    return r;
}

pii Offset::eval() const { return m_Offset + ::eval(m_From); }
bool Offset::isRdy() const { return c.contains(m_From); }

pii Between::eval() const { return (::eval(m_A) + ::eval(m_B)) / 2; }
bool Between::isRdy() const { return c.contains(m_A) && c.contains(m_B); }

// x -- 2 -- 4 -> 2 - (4 - 2) = 0
pii BetweenSideLeft::eval() const { return ::eval(m_A) - (::eval(m_B) - ::eval(m_A)); }
bool BetweenSideLeft::isRdy() const { return c.contains(m_A) && c.contains(m_B); }

// 2 -- 4 -- x -> 4 + (4 - 2) = 8
pii BetweenSideRight::eval() const { return ::eval(m_B) + (::eval(m_B) - ::eval(m_A)); }
bool BetweenSideRight::isRdy() const { return c.contains(m_A) && c.contains(m_B); }

auto part1([[maybe_unused]] std::string_view input) -> aoc::Answer {
    g.clear();
    c.clear();

    for (const auto& line : aoc::lines(input)) {
        const auto& split = line | views::split(' ') | ranges::to<vector<string>>();

        if (split[2] == "at") {
            // direct, warm cache
            c[split[0]] = parse(split[3]);
            g[split[0]] = Direct(parse(split[3]));
        } else if (split[2] == "between") {
            // between
            g[split[0]] = Between(split[3], split[5]);
        } else {
            // offset
            g[split[0]] = Offset(parse(split[2]), split[4]);
        }
    }

    auto res = ::eval("SHOVEL");

    return format("{},{}", res.first, res.second);
}

auto part2([[maybe_unused]] std::string_view input) -> aoc::Answer {
    g.clear();
    c.clear();

    vector<pair<Id, variant<Direct, Offset, Between, BetweenSideLeft, BetweenSideRight>>> v;

    for (const auto& line : aoc::lines(input)) {
        const auto& split = line | views::split(' ') | ranges::to<vector<string>>();

        if (split[2] == "at") {
            // direct, warm cache
            c[split[0]] = parse(split[3]);
            g[split[0]] = Direct(parse(split[3]));
        } else if (split[2] == "between") {
            // between 3 -- 0 -- 5
            g[split[0]] = Between(split[3], split[5]);
            g[split[3]] = BetweenSideLeft(split[0], split[5]);
            g[split[5]] = BetweenSideRight(split[3], split[0]);
            v.emplace_back(split[0], Between(split[3], split[5]));
            v.emplace_back(split[3], BetweenSideLeft(split[0], split[5]));
            v.emplace_back(split[5], BetweenSideRight(split[3], split[0]));
        } else {
            // offset
            g[split[0]] = Offset(parse(split[2]), split[4]);
            g[split[4]] = Offset(parse(split[2]), split[0]);
            auto off = parse(split[2]);
            v.emplace_back(split[0], Offset(off, split[4]));
            v.emplace_back(split[4], Offset(pii { 0, 0 } - off, split[0]));
        }
    }

    while (true) {
        bool did = false;

        for (const auto& [id, rule] : v) {
            cout << c.size() << endl;

            if (c.contains(id))
                continue;

            auto isRdy = visit([](const auto& o) { return o.isRdy(); }, rule);

            if (isRdy) {
                cout << "RDY?" << endl;
            }

            if (isRdy) {
                c[id] = visit([](const auto& o) { return o.eval(); }, rule);
                did = true;
            }
        }

        if (!did)
            break;
    }

    auto res = c["X"];
    return format("{},{}", res.first, res.second);
}

} // namespace

auto main(int argc, char** argv) -> int {
    return aoc::run(
        {
            .day = 7,
            .part1 = part1,
            .part2 = part2,
            .examples = {
                { .input = example, .part1 = "10185,13797", .part2 = {} },
            },
        },
        argc, argv);
}
