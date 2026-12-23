#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
namespace rng = std::ranges;
namespace vw = std::views;

using i32 = int32_t;
using u32 = uint32_t;
using i64 = int64_t;
using u64 = uint64_t;
using i128 = __int128;
using u128 = unsigned __int128;


[[gnu::unused]] static const auto lc_fast_io{[] {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  cout.tie(nullptr);
  return 0;
}()};

constexpr i64 INF{1LL << 60};
constexpr i32 len(const auto &v) { return static_cast<i32>(v.size()); }

template <class T> struct Grid {
  using S = conditional_t<is_same_v<T, bool>, char, T>;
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

template <class K, class V, class H = SafeHash>
using hash_map = __gnu_pbds::gp_hash_table<K, V, H>;
template <class K, class V, class H = SafeHash>
using hash_map = unordered_map<K, V, H>;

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
