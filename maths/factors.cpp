// LeetCode C++23 helper (Clang 19 + GCC 14 libstdc++ + ASan)
// Paste above `class Solution`. Avoid mutable globals (reused across test
// cases).
#include <cstdlib>

#if __has_include(<bits/stdc++.h>)
#include <bits/stdc++.h> // explicit, so nothing depends on LeetCode's hidden preamble
#else
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <ranges>
#include <set>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#endif
#if __has_include(<ext/pb_ds/assoc_container.hpp>)
#include <ext/pb_ds/assoc_container.hpp>
#endif

using namespace std;
namespace rng = std::ranges;
namespace vw = std::views;

using i32 = int32_t;
using u32 = uint32_t;
using i64 = int64_t;
using u64 = uint64_t;
using i128 = __int128;
using u128 = unsigned __int128;

// Speeds up LeetCode's own cin/cout driver. Runs once before main; holds no
// state.
[[maybe_unused]] static const auto lc_fast_io{[] {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  cout.tie(nullptr);
  return 0;
}()};

constexpr i64 INF{1LL << 60};
constexpr i32 len(const auto &v) { return static_cast<i32>(v.size()); }

// Flat 1-allocation 2D grid: g[r, c] (fewer allocations than vector<vector<T>>,
// good under ASan)
template <class T> struct Grid {
  using S = conditional_t<is_same_v<T, bool>, char,
                          T>; // vector<bool> has no real references
  i32 R{}, C{};
  vector<S> a;
  Grid() = default;
  Grid(i32 r, i32 c, const T &val = T{})
      : R(r), C(c), a(static_cast<size_t>(r) * c, static_cast<S>(val)) {}
  S &operator[](i32 r, i32 c) { return a[static_cast<size_t>(r) * C + c]; }
  const S &operator[](i32 r, i32 c) const {
    return a[static_cast<size_t>(r) * C + c];
  }
};

struct SafeHash {
  // keys must be integers or pairs of integers
  static inline const u64 seed{
      static_cast<u64>(chrono::steady_clock::now().time_since_epoch().count())};
  static u64 splitmix64(u64 x) noexcept {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
  }
  size_t operator()(u64 x) const noexcept {
    return static_cast<size_t>(splitmix64(x + seed));
  }
  template <class A, class B>
  size_t operator()(const pair<A, B> &p) const noexcept {
    const u64 h1{splitmix64(static_cast<u64>(p.first) + seed)};
    const u64 h2{
        splitmix64(static_cast<u64>(p.second) + seed + 0x9e3779b97f4a7c15ULL)};
    return static_cast<size_t>(splitmix64(h1 ^ (h2 * 0x9e3779b97f4a7c15ULL)));
  }
};

// Open-addressed hash map; use .find() != .end() (no .count / .contains)
#if __has_include(<ext/pb_ds/assoc_container.hpp>)
template <class K, class V, class H = SafeHash>
using hash_map = __gnu_pbds::gp_hash_table<K, V, H>;
#else
template <class K, class V, class H = SafeHash>
using hash_map = unordered_map<K, V, H>;
#endif

template <class T, class U>
  requires requires(U u) { T{u}; }
constexpr bool chmin(T &a, const U &b) {
  if constexpr (is_same_v<T, U>)
    return b < a ? (a = b, true) : false;
  else {
    const T v{b};
    return v < a ? (a = v, true) : false;
  }
}
template <class T, class U>
  requires requires(U u) { T{u}; }
constexpr bool chmax(T &a, const U &b) {
  if constexpr (is_same_v<T, U>)
    return a < b ? (a = b, true) : false;
  else {
    const T v{b};
    return a < v ? (a = v, true) : false;
  }
}

constexpr i64 floor_div(i64 a, i64 b) {
  return a / b - (a % b != 0 && (a < 0) != (b < 0));
}
constexpr i64 ceil_div(i64 a, i64 b) {
  return a / b + (a % b != 0 && (a < 0) == (b < 0));
}
constexpr i64 first_true(i64 lo, i64 hi, auto pred) {
  while (lo < hi) {
    const i64 m{midpoint(lo, hi)};
    if (pred(m))
      hi = m;
    else
      lo = m + 1;
  }
  return lo;
}
auto sorted_unique(auto v) {
  rng::sort(v);
  v.erase(rng::unique(v).begin(), v.end());
  return v;
}

// Function to print Factors of a number
void factors(i64 num) noexcept {
  for (i64 i{1}; i <= num / i; ++i) { // Safe instead of i*i <= n use i <= n/i
    if (num % i == 0)
      print("{0} {1} ", i, num / i);
  }
  println();
  return;
}
void factorsSorted(i64 num) noexcept {
  vector<i64> vec{};
  for (i64 i{1}; i <= num / i; ++i) {
    if (num % i == 0) {
      print("{0} ", i);
      vec.push_back(num / i);
    }
  }
  size_t it = vec[vec.size() - 1] * vec[vec.size() - 1] == num ? vec.size() - 1
                                                               : vec.size();
  for (; it > 0; --it)
    print("{} ", vec[it - 1]);

  println();
  return;
}

int main() {
  i64 num{};
  cin >> num;
  factors(num);
  factorsSorted(num);
  return EXIT_SUCCESS;
}
