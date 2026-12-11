#include "prelude.hpp"

namespace
{

constexpr std::string_view example = R"(
..........
.|.F..|...
..|....-..
...L.F-..J
L...#...-.
.....-...|
..7#L..|..
|.........
..||..-.-.
..........
)";

enum Trace_t : char {
    Obstruction = '#',
    Damaged = '.',
    Vertical = '|',
    Horizontal = '-',
    TopLeft = 'F',
    TopRight = '7',
    BottomLeft = 'L',
    BottomRight = 'J',
};

enum class State {
    Blocked,
    Trace,
    Empty,
};

struct Point
{
    Trace_t m_Trace;
    State m_Top, m_Right, m_Bottom, m_Left;

    constexpr explicit Point(Trace_t t) : Point(t, sides(t)) {}

private:
    struct Sides
    {
        State top, right, bottom, left;
    };

    constexpr Point(Trace_t t, Sides s) : m_Trace(t), m_Top(s.top), m_Right(s.right), m_Bottom(s.bottom), m_Left(s.left) {}

    static constexpr Sides sides(Trace_t t) {
        constexpr State B = State::Blocked, T = State::Trace, E = State::Empty;

        switch (t) {
        case Obstruction:
            return { B, B, B, B };
        case Damaged:
            return { E, E, E, E };
        case Vertical:
            return { T, B, T, B };
        case Horizontal:
            return { B, T, B, T };
        case TopLeft:
            return { B, T, T, B }; // F
        case TopRight:
            return { B, B, T, T }; // 7
        case BottomLeft:
            return { T, T, B, B }; // L
        case BottomRight:
            return { T, B, B, T }; // J
        }
        throw std::invalid_argument("invalid trace character");
    }
};

auto part1([[maybe_unused]] std::string_view input) -> aoc::Answer {
    vector<vector<Point>> grid;

    for (const auto& line : aoc::lines(input)) {
        std::vector<Point> l;
        for (char c : line) {
            l.emplace_back(static_cast<Trace_t>(c));
        }
        grid.push_back(l);
    }

    int yLen = grid.size();
    int xLen = grid[0].size();

    // Fix corners
    grid[0][0] = Point(TopLeft);
    grid[0][xLen - 1] = Point(TopRight);
    grid[yLen - 1][0] = Point(BottomLeft);
    grid[yLen - 1][xLen - 1] = Point(BottomRight);

    for (int y = 0; y < yLen; ++y) {
        for (int x = 0; x < xLen; ++x) {
            vector<State> s;
        }
    }

    return 2;
}

auto part2([[maybe_unused]] std::string_view input) -> aoc::Answer { return {}; }

} // namespace

auto main(int argc, char** argv) -> int {
    return aoc::run(
        {
            .day = 9,
            .part1 = part1,
            .part2 = part2,
            .examples = {
                { .input = example, .part1 = 1853455, .part2 = {} },
            },
        },
        argc, argv);
}
