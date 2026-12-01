#pragma once

// Every standard header comes first: the macros below (e.g. `all`) would break std headers included after them.
#include <algorithm>
#include <array>
#include <bit>
#include <bitset>
#include <cassert>
#include <cctype>
#include <charconv>
#include <chrono>
#include <climits>
#include <cmath>
#include <compare>
#include <complex>
#include <concepts>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <expected>
#include <format>
#include <functional>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <limits>
#include <list>
#include <map>
#include <memory>
#include <numbers>
#include <numeric>
#include <optional>
#include <print>
#include <queue>
#include <random>
#include <ranges>
#include <regex>
#include <set>
#include <span>
#include <sstream>
#include <stack>
#include <string>
#include <string_view>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <variant>
#include <vector>

#include "aoc.hpp"

using namespace std;

#define rep(i, a, b) for (int i = a; i < b; i++)
#define all(x) begin(x), end(x)
#define sz(x) static_cast<int>((x).size())
#define debug(x) cout << #x << " = " << x << endl;
#define vdebug(a) cout << #a << " = "; for (auto x : a) cout << x << " "; cout << endl;
#define inbounds(x, y, n, m) (0 <= (x) && (x) < (n) && 0 <= (y) && (y) < (m))

using ll = long long;

using pii = pair<int, int>;
using pll = pair<ll, ll>;

using vi = vector<int>;
using vll = vector<ll>;

inline const vector<pii> DIRECTIONS = {{0, -1}, {1, 0}, {0, 1}, {-1, 0}};
inline const vector<pii> DIAGONALS = {{-1, -1}, {1, -1}, {1, 1}, {-1, 1}};
