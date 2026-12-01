# Advent of Code 2026 — C++23

Each day is a single file, `src/days/dayNN.cpp`, and builds to its own executable. Running it checks your examples and then solves your input.

## Requirements

- A C++23 compiler: Apple Clang 17+, Clang 19+ or GCC 14+
- CMake 3.28+ and Ninja (`mise install` sets up both)

## Setup

Log in to adventofcode.com, copy the value of the `session` cookie from your browser's dev tools and save it in `.session` at the repo root. It is gitignored.

## Daily loop

```bash
mise run new 3        # creates src/days/day03.cpp and downloads inputs/day03.txt
mise run day 3        # builds day03, checks the examples, then solves your input
mise run day 3 -r     # same, as an optimized build without sanitizers
mise run test         # checks every day's examples (ctest)
```

A day file looks like this:

```cpp
#include "prelude.hpp"

namespace {

constexpr std::string_view example = R"(
3   4
4   3
)";

auto part1(std::string_view input) -> aoc::Answer {
    std::int64_t total = 0;
    for (const auto line : aoc::lines(input)) {
        total += aoc::numbers(line)[0];
    }
    return total;
}

auto part2(std::string_view) -> aoc::Answer { return {}; }

} // namespace

auto main(int argc, char** argv) -> int {
    return aoc::run({ .day = 3, .part1 = part1, .part2 = part2,
                      .examples = { { .input = example, .part1 = 7 } } },
                    argc, argv);
}
```

- `aoc::Answer` accepts any integer type or a string, so a part can return whatever type fits.
- If a part's examples fail, that part is not run on your real input.
- Leave `.part1` or `.part2` out of an example to skip that check. Add another example if part 2 uses a different input.
- The leading newline of an example literal and the trailing newline of each input are trimmed.
- `aoc.hpp` also provides `aoc::lines`, `aoc::parse<T>` and `aoc::numbers<T>`.
- Days include `prelude.hpp`: every standard header, `using namespace std`, and shorthands (`rep`, `all`, `sz`, `debug`, `vdebug`, `inbounds`, `ll`, `pii`, `vi`, `DIRECTIONS`, `DIAGONALS`).

## Build configuration

| Preset    | What it is                                                                                    |
| --------- | --------------------------------------------------------------------------------------------- |
| `debug`   | `-g`, AddressSanitizer + UBSan, bounds-checked standard library (libc++ hardening / `_GLIBCXX_ASSERTIONS`) |
| `release` | `-O3`, no checks                                                                              |

Both presets use strict warnings: `-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion -Wold-style-cast -Wnull-dereference …`, plus extra checks on GCC. To turn warnings into errors, add `-DCMAKE_COMPILE_WARNING_AS_ERROR=ON` when configuring.

The build writes `compile_commands.json` to `build/<preset>/` for clangd.

Without mise:

```bash
cmake --preset debug
cmake --build --preset debug --target day03 && ./build/debug/day03
ctest --preset debug
```
