---
name: review-day
description: Critically review the user's Advent of Code solution for a given day (src/days/dayNN.cpp) and propose simpler, faster or more modern C++23 approaches. Use when the user asks to review, critique, improve or modernize a day's solution.
argument-hint: <day>
---

# Review an AoC day

Review the solution for day `$ARGUMENTS`: `src/days/dayNN.cpp`, with the day zero-padded to two digits. If no day was given, ask which one.

This is a review, not a rewrite. Do not edit the user's day file unless they ask. Write proposals as code in your reply, and test them on scratch copies (see Verify).

## Gather context

1. Read `src/days/dayNN.cpp`, plus `src/prelude.hpp` and `src/aoc.hpp` to see which helpers exist.
2. Get the puzzle statement so you can judge correctness against the real problem, not only the examples:
   ```bash
   curl -s -A "aoc-2026-cpp review skill" -b "session=$(cat .session)" https://adventofcode.com/2026/day/N
   ```
   Read the `<article>` blocks. Part 2 appears only once the user has solved part 1. Never print or echo the session value.
3. Get the baseline: run `mise run day N` (examples plus debug/sanitizer run), then `mise run day N -r` for release timings.

## What to look for, most important first

1. **Correctness.** Look for:
   - integer overflow (`int` where the answer needs `ll`) and signed/unsigned mixing
   - off-by-one errors and grid edges
   - assumptions that hold for the example but not for real input (trailing whitespace, multi-digit numbers, negative numbers, empty lines)
   - undefined behavior
   - examples that don't cover the tricky case

   Every bug needs a concrete input that breaks it.
2. **Algorithm.** Check complexity against the real input size: brute force that only finishes by luck, a better data structure (heap or Dijkstra, prefix sums, union-find, memoization, bitsets, coordinate compression), or a math shortcut (cycle detection, CRT, closed form).
3. **Simplicity.** Look for code that could be shorter or clearer: duplicated parsing between parts, needless state, an `aoc.hpp` helper (`lines`, `numbers`, `parse`) or prelude helper (`DIRECTIONS`, `DIAGONALS`, `inbounds`) the user could have used.
4. **Modern C++23.** Suggest a modern alternative only where it reads better than the loop it replaces, never as decoration. Candidates:
   - views: `zip`, `adjacent`/`pairwise`, `slide`, `chunk`, `chunk_by`, `cartesian_product`, `split`, `stride`, `join_with`
   - algorithms: `ranges::fold_left`, `ranges::to`, `ranges::contains`, `ranges::sort` with projections
   - other features: structured bindings, `std::mdspan` for grids, `std::print`, `std::from_chars`, `constexpr`, `std::hash` for custom keys

## Ground rules

- The prelude is the user's deliberate competitive-programming style. Don't complain about `using namespace std`, the macros or the short aliases.
- Apple's libc++ is missing some C++23 pieces, for example `std::views::enumerate`. Never propose an API without compiling it here first.
- Prefer fewer, high-value findings over a long list of nits.

## Verify every proposal

Copy the day to the session scratchpad, apply the proposal, and build it with the exact flags this repo uses. Take the day's command from `build/debug/compile_commands.json`: drop `-c`, point `-o` and the source path at the scratch files, and add `-fsanitize=address,undefined` at link time. Don't put scratch copies in `src/days/`: CMake picks up every `day*.cpp` there as a target. Then:

- the scratch build must have no warnings
- examples must pass with `--test`
- it must print the same answers on the real input as the user's version
- for performance claims, give before/after timings from release builds (`-O3 -DNDEBUG`, no sanitizers)

Mark anything you could not verify as unverified.

## Report

Start with a one-paragraph verdict covering correctness, complexity and readability. Then give numbered findings, most important first. Each finding has:

- **What**: the issue, citing `src/days/dayNN.cpp:line`
- **Why it matters**: the failing input, the complexity change, or the readability gain
- **Proposal**: a minimal before/after snippet
- **Verified**: the build/test/timing result

End with an offer to apply the selected findings to the day file.
