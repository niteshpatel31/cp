// C++23 CP template. Build: g++ -std=c++23 -O2 -DLOCAL a.cpp (GCC 13+; MinGW
// GCC 14: add -lstdc++exp)
#include <bits/stdc++.h>

#if __has_include(<print>)
#include <print>
#else // GCC 13: minimal std::print / std::println built on <format>
#include <format>
namespace std {
template <class... A> void print(FILE *f, format_string<A...> s, A &&...a) {
  fputs(vformat(s.get(), make_format_args(a...)).c_str(), f);
}
template <class... A> void print(format_string<A...> s, A &&...a) {
  print(stdout, s, std::forward<A>(a)...);
}
template <class... A> void println(FILE *f, format_string<A...> s, A &&...a) {
  print(f, "{}\n", vformat(s.get(), make_format_args(a...)));
}
template <class... A> void println(format_string<A...> s, A &&...a) {
  println(stdout, s, std::forward<A>(a)...);
}
} // namespace std
#endif
using namespace std;
namespace rng = std::ranges;
namespace vw = std::views;
using i32 = int;
using u32 = unsigned;
using i64 = long long;
using u64 = unsigned long long;
using i128 = __int128;
using u128 = unsigned __int128;
constexpr i64 INF{1LL << 62};
constexpr i32 len(const auto &v) {
  return static_cast<i32>(v.size());
} // signed size

// debug: dbg(x, y) prints to stderr, only with -DLOCAL
void dbg_one(const auto &x) {
  using T = remove_cvref_t<decltype(x)>;
  if constexpr (is_default_constructible_v<formatter<T>>)
    std::print(stderr, "{} ", x);
  else if constexpr (requires { tuple_size<T>::value; }) {
    std::print(stderr, "( ");
    apply([](const auto &...e) { (dbg_one(e), ...); }, x);
    std::print(stderr, ") ");
  } else {
    std::print(stderr, "[ ");
    for (const auto &e : x)
      dbg_one(e);
    std::print(stderr, "] ");
  }
}
#ifdef LOCAL
#define dbg(...)                                                               \
  [](const auto &...a) {                                                       \
    std::print(stderr, "[{}] = ", #__VA_ARGS__);                               \
    (dbg_one(a), ...);                                                         \
    std::println(stderr, "");                                                  \
  }(__VA_ARGS__)
#else
#define dbg(...) ((void)0)
#endif

// input / output
template <class T = i32> T read() {
  if constexpr (is_same_v<T, i128> ||
                is_same_v<T, u128>) { // cin has no 128-bit input
    const string s{read<string>()};
    u128 x{};
    for (const char c : s)
      if (c != '-')
        x = x * 10 + static_cast<u32>(c - '0');
    return static_cast<T>(s[0] == '-' ? -x : x);
  } else {
    T x{};
    cin >> x;
    return x;
  }
}
template <class T = i32> vector<T> read_vec(i32 n) {
  vector<T> v(n);
  for (auto &x : v)
    x = read<T>();
  return v;
} // () = n elements
void print_vec(auto &&r) { // space separated; bool prints as 0/1
  for (string_view sep{}; auto &&x : r) {
    if constexpr (is_same_v<rng::range_value_t<decltype(r)>, bool>)
      std::print("{}{:d}", sep, bool{x});
    else
      std::print("{}{}", sep, x);
    sep = " ";
  }
  std::println("");
}
void yes_no(bool ok) { std::println("{}", ok ? "YES" : "NO"); }
// a = min(a, b) / max(a, b); returns true if changed; refuses narrowing (i64
// into i32)
template <class T, class U>
  requires requires(U u) { T{u}; }
bool chmin(T &a, U b) {
  return b < a ? a = b, true : false;
}
template <class T, class U>
  requires requires(U u) { T{u}; }
bool chmax(T &a, U b) {
  return a < b ? a = b, true : false;
}

// math and search helpers
constexpr i64 floor_div(i64 a, i64 b) {
  return a / b - (a % b != 0 && (a < 0) != (b < 0));
}
constexpr i64 ceil_div(i64 a, i64 b) {
  return a / b + (a % b != 0 && (a < 0) == (b < 0));
}
i64 first_true(i64 lo, i64 hi,
               auto pred) { // first x in [lo, hi) with pred(x), else hi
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
} // coordinate compression
struct SafeHash { // randomised hash against anti-hash tests: unordered_map<i64,
                  // T, SafeHash>
  size_t operator()(u64 x) const {
    static const u64 seed{static_cast<u64>(
        chrono::steady_clock::now().time_since_epoch().count())};
    x += seed + 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
  }
};

[[gnu::always_inline]] inline void solve(void) noexcept {}

signed main() {
  ios::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
  i32 t{read()}; // number of tests
  while (t--)
    solve();
}
