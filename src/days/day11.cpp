#include "prelude.hpp"
#include <atomic>
#include <cstdio>
#include <numeric>
#include <thread>

namespace
{

constexpr std::string_view example = R"(
acc = acc + 48 if acc < 460
acc = 1538 - acc
acc = 2109 - acc if acc > 1055
acc = acc + 513
acc = acc + -8 if acc > 1554
acc = 3937 - acc
acc = 4773 - acc if acc > 2385
acc = acc + 1 if acc > 2380
acc = 4765 - acc if acc < 2382
acc = acc + -1 if acc < 2384
acc = 4769 - acc if acc < 2385
acc = acc + -359
)";

struct Instr
{
    bool add;
    long v;
    std::optional<std::pair<char, long>> cond;

    auto apply(const long acc) const -> long {
        if (cond) {
            if (auto [op, n] = *cond; op == '<' ? acc >= n : acc <= n)
                return acc;
        }
        return add ? acc + v : v - acc;
    }
};

auto part1([[maybe_unused]] std::string_view input) -> aoc::Answer {
    std::vector<Instr> prog;

    for (auto line : input | std::views::split('\n')) {
        auto split = line | std::views::split(' ') | std::ranges::to<std::vector<std::string>>();

        const bool add = split[2] == "acc";
        Instr in { .add = add, .v = aoc::parse(add ? split[4] : split[2]), .cond = std::nullopt };

        if (split.size() == 9)
            in.cond = { { split[7][0], aoc::parse(split[8]) } };

        prog.push_back(in);
    }

    ll acc = 2026;

    for (const auto& p : prog)
        acc = p.apply(acc);

    return acc;
}

auto part2([[maybe_unused]] std::string_view input) -> aoc::Answer {
    std::vector<Instr> prog;

    for (auto line : input | std::views::split('\n')) {
        auto split = line | std::views::split(' ') | std::ranges::to<std::vector<std::string>>();

        const bool add = split[2] == "acc";
        Instr in { .add = add, .v = aoc::parse(add ? split[4] : split[2]), .cond = std::nullopt };

        if (split.size() == 9)
            in.cond = { { split[7][0], aoc::parse(split[8]) } };

        prog.push_back(in);
    }

    const unsigned n = max(1u, thread::hardware_concurrency());
    const ll lo = numeric_limits<int>::min(), hi = numeric_limits<int>::max();
    const ll total = hi - lo + 1;

    vector<size_t> counts(n);
    atomic<ll> done = 0;
    {
        vector<jthread> threads;
        for (unsigned t = 0; t < n; ++t)
            threads.emplace_back([&, t] {
                const ll begin = lo + total * t / n, end = lo + total * (t + 1) / n;
                size_t c = 0;
                for (ll i = begin; i < end; ++i) {
                    ll acc = i;
                    for (const auto& p : prog)
                        acc = p.apply(acc);
                    if (acc == 2026)
                        ++c;
                    if ((i & 0xFFFFFF) == 0) {
                        ll d = done += 1 << 24;
                        printf("%.1f%%\n", 100.0 * d / total);
                    }
                }
                counts[t] = c;
            });
    }

    return accumulate(counts.begin(), counts.end(), size_t { 0 });
}

} // namespace

auto main(int argc, char** argv) -> int {
    return aoc::run(
        {
            .day = 11,
            .part1 = part1,
            .part2 = part2,
            .examples = {
                { .input = example, .part1 = 3545, .part2 = 40 },
            },
        },
        argc, argv);
}
