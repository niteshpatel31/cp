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

// number modulo a prime M
template <u32 M> struct ModInt {
  static_assert(M < (1U << 31));
  u32 v{};
  constexpr ModInt() = default;
  constexpr ModInt(i64 x) : v{static_cast<u32>((x % M + M) % M)} {}
  constexpr ModInt &operator+=(ModInt o) {
    if ((v += o.v) >= M)
      v -= M;
    return *this;
  }
  constexpr ModInt &operator-=(ModInt o) {
    if ((v += M - o.v) >= M)
      v -= M;
    return *this;
  }
  constexpr ModInt &operator*=(ModInt o) {
    v = static_cast<u32>(u64{v} * o.v % M);
    return *this;
  }
  constexpr ModInt &operator/=(ModInt o) { return *this *= o.inv(); }
  constexpr ModInt operator-() const { return ModInt{} - *this; }
  friend constexpr ModInt operator+(ModInt a, ModInt b) { return a += b; }
  friend constexpr ModInt operator-(ModInt a, ModInt b) { return a -= b; }
  friend constexpr ModInt operator*(ModInt a, ModInt b) { return a *= b; }
  friend constexpr ModInt operator/(ModInt a, ModInt b) { return a /= b; }
  friend constexpr bool operator==(ModInt, ModInt) = default;
  constexpr ModInt pow(u64 e) const {
    ModInt r{1}, b{*this};
    for (; e; e >>= 1, b *= b)
      if (e & 1)
        r *= b;
    return r;
  }
  constexpr ModInt inv() const { return pow(M - 2); } // Fermat
};
template <u32 M>
struct std::formatter<ModInt<M>>
    : std::formatter<u32> { // lets println print a Mint
  auto format(ModInt<M> x, auto &c) const {
    return std::formatter<u32>::format(x.v, c);
  }
};
constexpr u32 MOD{998244353}; // NTT below needs exactly this modulus
using Mint = ModInt<MOD>;

struct Binomial {          // nCr in O(1); tables grow on demand
  vector<Mint> f{1}, g{1}; // factorials, inverse factorials
  Mint C(i32 n, i32 r) {
    if (r < 0 || r > n)
      return {};
    if (const i32 old{len(f)}; n >= old) {
      const i32 m{max(n + 1, 2 * old)};
      f.resize(m), g.resize(m);
      for (i32 i{old}; i < m; ++i)
        f[i] = f[i - 1] * i;
      g[m - 1] = f[m - 1].inv();
      for (i32 i{m - 1}; i > old; --i)
        g[i - 1] = g[i] * i;
    }
    return f[n] * g[r] * g[n - r];
  }
} binom;

namespace ntt {        // polynomial multiplication mod 998244353
vector<Mint> rt{0, 1}; // cached roots of unity
vector<Mint> convolve(vector<Mint> a, vector<Mint> b) {
  if (a.empty() || b.empty())
    return {};
  const size_t need{a.size() + b.size() - 1};
  if (min(a.size(), b.size()) <= 40) { // small input: plain O(nm)
    vector<Mint> c(need);
    for (size_t i{}; i < a.size(); ++i)
      for (size_t j{}; j < b.size(); ++j)
        c[i + j] += a[i] * b[j];
    return c;
  }
  const i32 n{static_cast<i32>(bit_ceil(need))};
  assert(n <= 1 << 23);
  while (len(rt) < n) { // grow root table
    const i32 h{len(rt)};
    const Mint z{Mint{3}.pow((MOD - 1) / (2 * h))}; // 3 = primitive root
    rt.resize(2 * h);
    for (i32 i{h / 2}; i < h; ++i)
      rt[2 * i] = rt[i], rt[2 * i + 1] = rt[i] * z;
  }
  a.resize(n), b.resize(n);
  auto dif = [n](vector<Mint> &p) { // forward transform, bit-reversed output
    for (i32 h{n / 2}; h; h /= 2)
      for (i32 s{}; s < n; s += 2 * h)
        for (i32 j{}; j < h; ++j) {
          const Mint u{p[s + j]}, v{p[s + h + j]};
          p[s + j] = u + v, p[s + h + j] = (u - v) * rt[h + j];
        }
  };
  dif(a), dif(b);
  for (i32 i{}; i < n; ++i)
    a[i] *= b[i];
  for (i32 h{1}; h < n; h *= 2)
    for (i32 s{}; s < n; s += 2 * h)
      for (i32 j{}; j < h; ++j) { // inverse
        const Mint u{a[s + j]}, v{a[s + h + j] * rt[h + j]};
        a[s + j] = u + v, a[s + h + j] = u - v;
      }
  rng::reverse(a.begin() + 1, a.end());
  a.resize(need);
  const Mint inv_n{Mint{n}.inv()};
  for (auto &x : a)
    x *= inv_n;
  return a;
}
vector<Mint>
product(vector<vector<Mint>> p) { // multiply many polynomials, pair by pair
  if (p.empty())
    return {1};
  for (size_t i{}; i + 1 < p.size(); i += 2)
    p.push_back(convolve(std::move(p[i]), std::move(p[i + 1])));
  return p.back();
}
} // namespace ntt

struct DSU { // union-find; p[x] < 0 means root with size -p[x]
  vector<i32> p;
  i32 groups; // number of components
  explicit DSU(i32 n) : p(n, -1), groups{n} {}
  i32 find(i32 x) { return p[x] < 0 ? x : p[x] = find(p[x]); }
  i32 size(i32 x) { return -p[find(x)]; }
  bool unite(i32 a, i32 b) {
    a = find(a), b = find(b);
    if (a == b)
      return false;
    if (p[a] > p[b])
      swap(a, b);
    p[a] += p[b], p[b] = a, --groups;
    return true;
  }
};

template <class T> struct Fenwick { // point add, range sum, 0-indexed
  vector<T> t;
  explicit Fenwick(i32 n) : t(n + 1) {}
  void add(i32 i, T x) {
    for (++i; i < len(t); i += i & -i)
      t[i] += x;
  }
  T sum(i32 r) const {
    T s{};
    for (; r > 0; r -= r & -r)
      s += t[r];
    return s;
  } // [0, r)
  T sum(i32 l, i32 r) const { return sum(r) - sum(l); } // [l, r)
};

template <class T, class Op>
struct SegTree { // point set, range query [l, r); id = identity element
  i32 n;
  T id;
  Op op;
  vector<T> t;
  SegTree(i32 size, T identity, Op f)
      : n{size}, id{identity}, op{f}, t(2 * size, identity) {}
  void set(i32 i, T x) {
    for (t[i += n] = x; i >>= 1;)
      t[i] = op(t[2 * i], t[2 * i + 1]);
  }
  T query(i32 l, i32 r) const {
    T a{id}, b{id};

// C++23 CP template (GCC 14+): g++ -std=c++23 -O2 -DLOCAL solution.cpp
#include <bits/stdc++.h>
#include <print>

    using namespace std;
    namespace rng = std::ranges;
    namespace vw = std::views;

    using i32 = int;
    using u32 = unsigned;
    using i64 = long long;
    using u64 = unsigned long long;
    using i128 = __int128;          // about ±1.7e38
    using u128 = unsigned __int128; // about 3.4e38

    // ---------- debug: prints to stderr only with -DLOCAL ----------
    void dbg_one(const auto &x) {
      if constexpr (is_default_constructible_v<
                        std::formatter<remove_cvref_t<decltype(x)>>>)
        std::print(stderr, "{} ", x);
      else if constexpr (requires {
                           tuple_size<remove_cvref_t<decltype(x)>>::value;
                         }) { // pair, tuple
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

    // ---------- I/O helpers ----------
    template <class T = i32> T read() {
      if constexpr (is_same_v<T, i128> ||
                    is_same_v<T, u128>) { // cin has no 128-bit input
        const string s{read<string>()};
        u128 x{};
        for (const char c : s)
          if (c != '-')
            x = x * 10 + static_cast<u32>(c - '0');
        return static_cast<T>(s.starts_with('-') ? -x : x);
      } else {
        T x{};
        cin >> x;
        return x;
      }
    }
    template <class T = i32> vector<T> read_vec(size_t n) {
      vector<T> v(n); // () means "n elements"; {} would mean "one element, n"
      for (auto &x : v)
        x = read<T>();
      return v;
    }
    void print_vec(auto &&r) { // space separated, then newline
      for (string_view sep{}; auto &&x : r) {
        if constexpr (is_same_v<rng::range_value_t<decltype(r)>, bool>)
          std::print("{}{:d}", sep, bool{x}); // 0 / 1
        else
          std::print("{}{}", sep, x);
        sep = " ";
      }
      std::println("");
    }
    void yes_no(bool ok) { std::println("{}", ok ? "YES" : "NO"); }
    // a = min(a, b) or max(a, b); refuses to compile if b would be narrowed
    // (i64 into i32)
    template <class T, class U>
      requires requires(U u) { T{u}; }
    bool chmin(T & a, U b) {
      return b < a ? a = b, true : false;
    }
    template <class T, class U>
      requires requires(U u) { T{u}; }
    bool chmax(T & a, U b) {
      return a < b ? a = b, true : false;
    }

    // ---------- small math and search tools ----------
    constexpr i64 INF{1LL << 62};
    constexpr i64 floor_div(i64 a, i64 b) {
      return a / b - (a % b != 0 && (a < 0) != (b < 0));
    }
    constexpr i64 ceil_div(i64 a, i64 b) {
      return a / b + (a % b != 0 && (a < 0) == (b < 0));
    }
    i64 first_true(
        i64 lo, i64 hi,
        auto pred) { // binary search: first x in [lo, hi) with pred(x), else hi
      while (lo < hi) {
        const i64 mid{midpoint(lo, hi)};
        if (pred(mid))
          hi = mid;
        else
          lo = mid + 1;
      }
      return lo;
    }
    auto sorted_unique(auto v) { // for coordinate compression
      rng::sort(v);
      v.erase(rng::unique(v).begin(), v.end());
      return v;
    }
    struct SafeHash { // randomised hash, protects unordered_map from anti-hash
                      // tests
      size_t operator()(u64 x) const {
        static const u64 seed{static_cast<u64>(
            chrono::steady_clock::now().time_since_epoch().count())};
        x += seed + 0x9e3779b97f4a7c15ULL; // splitmix64
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
      }
    };

    // ---------- arithmetic modulo a prime M ----------
    template <u32 M> struct ModInt {
      static_assert(M < (1U << 31), "addition would overflow u32");
      u32 v{};
      constexpr ModInt() = default;
      constexpr ModInt(i64 x)
          : v{static_cast<u32>((x % M + M) % M)} {} // handles negatives
      constexpr ModInt &operator+=(ModInt o) {
        if ((v += o.v) >= M)
          v -= M;
        return *this;
      }
      constexpr ModInt &operator-=(ModInt o) {
        if ((v += M - o.v) >= M)
          v -= M;
        return *this;
      }
      constexpr ModInt &operator*=(ModInt o) {
        v = static_cast<u32>(u64{v} * o.v % M);
        return *this;
      }
      constexpr ModInt &operator/=(ModInt o) { return *this *= o.inv(); }
      constexpr ModInt operator-() const { return ModInt{} - *this; }
      friend constexpr ModInt operator+(ModInt a, ModInt b) { return a += b; }
      friend constexpr ModInt operator-(ModInt a, ModInt b) { return a -= b; }
      friend constexpr ModInt operator*(ModInt a, ModInt b) { return a *= b; }
      friend constexpr ModInt operator/(ModInt a, ModInt b) { return a /= b; }
      friend constexpr bool operator==(ModInt, ModInt) = default;
      constexpr ModInt pow(u64 e) const { // binary exponentiation
        ModInt r{1}, b{*this};
        for (; e; e >>= 1, b *= b)
          if (e & 1)
            r *= b;
        return r;
      }
      constexpr ModInt inv() const {
        retu // C++23 CP template (GCC 14+): g++ -std=c++23 -O2 -DLOCAL
             // solution.cpp
#include <bits/stdc++.h>
#include <print>
            using namespace std;
        namespace rng = std::ranges;
        namespace vw = std::views;

        using i32 = int;
        using u32 = unsigned;
        using i64 = long long;
        using u64 = unsigned long long;
        using i128 = __int128;          // about ±1.7e38
        using u128 = unsigned __int128; // about 3.4e38

        // ---------- debug: prints to stderr only with -DLOCAL ----------
        void dbg_one(const auto &x) {
          if constexpr (is_default_constructible_v<
                            std::formatter<remove_cvref_t<decltype(x)>>>)
            std::print(stderr, "{} ", x);
          else if constexpr (requires {
                               tuple_size<remove_cvref_t<decltype(x)>>::value;
                             }) { // pair, tuple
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

        // ---------- I/O helpers ----------
        template <class T = i32> T read() {
          if constexpr (is_same_v<T, i128> ||
                        is_same_v<T, u128>) { // cin has no 128-bit input
            const string s{read<string>()};
            u128 x{};
            for (const char c : s)
              if (c != '-')
                x = x * 10 + static_cast<u32>(c - '0');
            return static_cast<T>(s.starts_with('-') ? -x : x);
          } else {
            T x{};
            cin >> x;
            return x;
          }
        }
        template <class T = i32> vector<T> read_vec(size_t n) {
          vector<T> v(
              n); // () means "n elements"; {} would mean "one element, n"
          for (auto &x : v)
            x = read<T>();
          return v;
        }
        void print_vec(auto &&r) { // space separated, then newline
          for (string_view sep{}; auto &&x : r) {
            if constexpr (is_same_v<rng::range_value_t<decltype(r)>, bool>)
              std::print("{}{:d}", sep, bool{x}); // 0 / 1
            else
              std::print("{}{}", sep, x);
            sep = " ";
          }
          std::println("");
        }
        void yes_no(bool ok) { std::println("{}", ok ? "YES" : "NO"); }
        // a = min(a, b) or max(a, b); refuses to compile if b would be narrowed
        // (i64 into i32)
        template <class T, class U>
          requires requires(U u) { T{u}; }
        bool chmin(T & a, U b) {
          return b < a ? a = b, true : false;
        }
        template <class T, class U>
          requires requires(U u) { T{u}; }
        bool chmax(T & a, U b) {
          return a < b ? a = b, true : false;
        }

        // ---------- small math and search tools ----------
        constexpr i64 INF{1LL << 62};
        constexpr i64 floor_div(i64 a, i64 b) {
          return a / b - (a % b != 0 && (a < 0) != (b < 0));
        }
        constexpr i64 ceil_div(i64 a, i64 b) {
          return a / b + (a % b != 0 && (a < 0) == (b < 0));
        }
        i64 first_true(i64 lo, i64 hi,
                       auto pred) { // binary search: first x in [lo, hi) with
                                    // pred(x), else hi
          while (lo < hi) {
            const i64 mid{midpoint(lo, hi)};
            if (pred(mid))
              hi = mid;
            else
              lo = mid + 1;
          }
          return lo;
        }
        auto sorted_unique(auto v) { // for coordinate compression
          rng::sort(v);
          v.erase(rng::unique(v).begin(), v.end());
          return v;
        }
        struct SafeHash { // randomised hash, protects unordered_map from
                          // anti-hash tests
          size_t operator()(u64 x) const {
            static const u64 seed{static_cast<u64>(
                chrono::steady_clock::now().time_since_epoch().count())};
            x += seed + 0x9e3779b97f4a7c15ULL; // splitmix64
            x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
            x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
            return x ^ (x >> 31);
          }
        };

        // ---------- arithmetic modulo a prime M ----------
        template <u32 M> struct ModInt {
          static_assert(M < (1U << 31), "addition would overflow u32");
          u32 v{};
          constexpr ModInt() = default;
          constexpr ModInt(i64 x)
              : v{static_cast<u32>((x % M + M) % M)} {} // handles negatives
          constexpr ModInt &operator+=(ModInt o) {
            if ((v += o.v) >= M)
              v -= M;
            return *this;
          }
          constexpr ModInt &operator-=(ModInt o) {
            if ((v += M - o.v) >= M)
              v -= M;
            return *this;
          }
          constexpr ModInt &operator*=(ModInt o) {
            v = static_cast<u32>(u64{v} * o.v % M);
            return *this;
          }
          constexpr ModInt &operator/=(ModInt o) { return *this *= o.inv(); }
          constexpr ModInt operator-() const { return ModInt{} - *this; }
          friend constexpr ModInt operator+(ModInt a, ModInt b) {
            return a += b;
          }
          friend constexpr ModInt operator-(ModInt a, ModInt b) {
            return a -= b;
          }
          friend constexpr ModInt operator*(ModInt a, ModInt b) {
            return a *= b;
          }
          friend constexpr ModInt operator/(ModInt a, ModInt b) {
            return a /= b;
          }
          friend constexpr bool operator==(ModInt, ModInt) = default;
          constexpr ModInt pow(u64 e) const { // binary exponentiation
            ModInt r{1}, b{*this};
            for (; e; e >>= 1, b *= b)
              if (e & 1)
                r *= b;
            return r;
          }
          constexpr ModInt inv() const {
            return pow(M - 2);
          } // Fermat's little theorem
        };
        template <u32 M>
        struct std::formatter<ModInt<M>>
            : std::formatter<u32> { // enables println
          auto format(ModInt<M> x, auto &ctx) const {
            return std::formatter<u32>::format(x.v, ctx);
          }
        };
        constexpr u32 MOD{998244353};
        using Mint = ModInt<MOD>;

        // ---------- nCr with factorials that grow on demand ----------
        struct Binomial {
          vector<Mint> f{1}, g{1}; // factorials and inverse factorials
          Mint C(i32 n, i32 r) {
            if (r < 0 || r > n)
              return {};
            if (const i32 old{static_cast<i32>(f.size())}; n >= old) {
              const i32 len{max(n + 1, 2 * old)};
              f.resize(len), g.resize(len);
              for (i32 i{old}; i < len; ++i)
                f[i] = f[i - 1] * i;
              g[len - 1] = f[len - 1].inv();
              for (i32 i{len - 1}; i > old; --i)
                g[i - 1] = g[i] * i;
            }
            return f[n] * g[r] * g[n - r];
          }
        } binom;

        // ---------- NTT: multiply polynomials in O(n log n) ----------
        namespace ntt {
        vector<Mint> rt{0, 1}; // cached roots of unity

        vector<Mint> convolve(vector<Mint> a, vector<Mint> b) {
          if (a.empty() || b.empty())
            return {};
          const size_t need{a.size() + b.size() - 1};
          if (min(a.size(), b.size()) <=
              40) { // small input: simple O(n*m) is faster
            vector<Mint> c(need);
            for (size_t i{}; i < a.size(); ++i)
              for (size_t j{}; j < b.size(); ++j)
                c[i + j] += a[i] * b[j];
            return c;
          }
          const i32 n{static_cast<i32>(bit_ceil(need))}; // next power of two
          assert(n <= (1 << 23));                   // limit of this modulus
          while (static_cast<i32>(rt.size()) < n) { // extend the root table
            const i32 h{static_cast<i32>(rt.size())};
            const Mint z{
                Mint{3}.pow((MOD - 1) / (2 * h))}; // 3 is a primitive root
            rt.resize(2 * h);
            for (i32 i{h / 2}; i < h; ++i)
              rt[2 * i] = rt[i], rt[2 * i + 1] = rt[i] * z;
          }
          a.resize(n), b.resize(n);
          auto dif =
              [n](vector<Mint> &p) { // forward transform, output bit-reversed
                for (i32 h{n / 2}; h; h /= 2)
                  for (i32 s{}; s < n; s += 2 * h)
                    for (i32 j{}; j < h; ++j) {
                      const Mint u{p[s + j]}, v{p[s + h + j]};
                      p[s + j] = u + v, p[s + h + j] = (u - v) * rt[h + j];
                    }
              };
          dif(a), dif(b);
          for (i32 i{}; i < n; ++i)
            a[i] *= b[i];               // pointwise product
          for (i32 h{1}; h < n; h *= 2) // transform back
            for (i32 s{}; s < n; s += 2 * h)
              for (i32 j{}; j < h; ++j) {
                const Mint u{a[s + j]}, v{a[s + h + j] * rt[h + j]};
                a[s + j] = u + v, a[s + h + j] = u - v;
              }
          rng::reverse(a.begin() + 1,
                       a.end()); // fixes index order of the inverse
          a.resize(need);
          const Mint inv_n{Mint{n}.inv()};
          for (auto &x : a)
            x *= inv_n;
          return a;
        }
        vector<Mint> product(
            vector<vector<Mint>> p) { // multiply many polynomials, pair by pair
          if (p.empty())
            return {1};
          for (size_t i{}; i + 1 < p.size(); i += 2)
            p.push_back(convolve(std::move(p[i]), std::move(p[i + 1])));
          return p.back();
        }
        } // namespace ntt

        // ---------- union-find: p[x] < 0 means x is a root of size -p[x]
        // ----------
        struct DSU {
          vector<i32> p;
          i32 groups; // number of components
          explicit DSU(i32 n) : p(n, -1), groups{n} {}
          i32 find(i32 x) {
            return p[x] < 0 ? x : p[x] = find(p[x]);
          } // path compression
          i32 size(i32 x) { return -p[find(x)]; }
          bool unite(i32 a, i32 b) {
            a = find(a), b = find(b);
            if (a == b)
              return false;
            if (p[a] > p[b])
              swap(a, b); // attach smaller to larger
            p[a] += p[b], p[b] = a, --groups;
            return true;
          }
        };

        // ---------- Fenwick tree: point add, range sum, 0-indexed ----------
        template <class T> struct Fenwick {
          vector<T> t;
          explicit Fenwick(i32 n) : t(n + 1) {}
          void add(i32 i, T x) {
            for (++i; i < static_cast<i32>(t.size()); i += i & -i)
              t[i] += x;
          }
          T sum(i32 r) const {
            T s{};
            for (; r > 0; r -= r & -r)
              s += t[r];
            return s;
          } // [0, r)
          T sum(i32 l, i32 r) const { return sum(r) - sum(l); } // [l, r)
        };

        // ---------- segment tree: point set, range query on [l, r) ----------
        template <class T, class Op> struct SegTree {
          i32 n;
          T id; // identity: 0 for sum, INF for min
          Op op;
          vector<T> t;
          SegTree(i32 size, T identity, Op f)
              : n{size}, id{identity}, op{f}, t(2 * size, identity) {}
          void set(i32 i, T x) {
            for (t[i += n] = x; i >>= 1;)
              t[i] = op(t[2 * i], t[2 * i + 1]);
          }
          T query(i32 l, i32 r) const {
            T a{id}, b{id}; // left and right parts, kept in order
            for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
              if (l & 1)
                a = op(a, t[l++]);
              if (r & 1)
                b = op(t[--r], b);
            }
            return op(a, b);
          }
        };

        // ---------- shortest paths: weights >= 0, INF = unreachable ----------
        using Graph = vector<vector<pair<i32, i64>>>; // g[u] = {(v, weight)}
        vector<i64> dijkstra(const Graph &g, i32 src) {
          vector<i64> d(g.size(), INF);
          priority_queue<pair<i64, i32>, vector<pair<i64, i32>>, greater<>> pq;
          d[src] = 0, pq.emplace(0, src);
          while (!pq.empty()) {
            const auto [du, u]{pq.top()};
            pq.pop();
            if (du > d[u])
              continue; // outdated entry
            for (const auto &[v, w] : g[u])
              if (chmin(d[v], du + w))
                pq.emplace(d[v], v);
          }
          return d;
        }

        // ---------- linear sieve: primes and fast factorisation up to n
        // ----------
        struct Sieve {
          vector<i32> spf, primes; // spf[x] = smallest prime factor of x
          explicit Sieve(i32 n) : spf(n + 1) {
            for (i32 i{2}; i <= n; ++i) {
              if (!spf[i])
                spf[i] = i, primes.push_back(i);
              for (const i32 p : primes) {
                if (p > spf[i] || i64{i} * p > n)
                  break;
                spf[i * p] = p;
              }
            }
          }
          bool is_prime(i32 x) const { return x > 1 && spf[x] == x; }
          vector<pair<i32, i32>> factorize(i32 x) const { // (prime, exponent)
            vector<pair<i32, i32>> f;
            while (x > 1) {
              const i32 p{spf[x]};
              i32 e{};
              for (; x % p == 0; x /= p)
                ++e;
              f.emplace_back(p, e);
            }
            return f;
          }
        };

        // ---------- Red-White Fence ----------
        [[gnu::always_inline]] inline void solve(void) noexcept {
          const i32 n{read()}, k{read()};
          auto white{read_vec(n)};
          const auto red{read_vec(k)};
          rng::sort(white);

          vector<vector<Mint>>
              ways; // ways[i][w]: fences using red[i] and w white boards
          for (const i32 b : red) {
            i32 once{}, slots{};
            // group equal white lengths that are shorter than the red board
            for (auto &&group :
                 rng::subrange{white.begin(), rng::lower_bound(white, b)} |
                     vw::chunk_by(rng::equal_to{})) {
              if (rng::distance(group) == 1)
                ++once; // one board: left or right side
              else
                slots += 2; // two or more: each side is optional
            }
            vector<Mint> single(once + 1), paired(slots + 1);
            for (Mint pw{1}; i32 j : vw::iota(0, once + 1))
              single[j] = binom.C(once, j) * pw, pw *= 2;
            for (i32 j : vw::iota(0, slots + 1))
              paired[j] = binom.C(slots, j);
            ways.push_back(ntt::convolve(std::move(single), std::move(paired)));
          }

          for (i32 q{read()}; q--;) {
            const i64 x{read<i64>()}; // wanted perimeter (even)
            Mint ans{};
            for (auto &&[b, w] : vw::zip(red, ways))
              if (const i64 used{x / 2 - b - 1}; used >= 0 && used < ssize(w))
                ans += w[used];
            std::println("{}", ans);
          }
        }

        signed main() {
          ios::sync_with_stdio(false); // fast input
          cin.tie(nullptr);
          cout.tie(nullptr);
          i32 t{1};
          // cin >> t;  // enable for multiple test cases
          while (t--)
            solve();
        }
        rn pow(M - 2);
      } // Fermat's little theorem
    };

    template <u32 M>
    struct std::formatter<ModInt<M>> : std::formatter<u32> { // enables println
      auto format(ModInt<M> x, auto &ctx) const {
        return std::formatter<u32>::format(x.v, ctx);
      }
    };
    constexpr u32 MOD{998244353};
    using Mint = ModInt<MOD>;

    // ---------- nCr with factorials that grow on demand ----------
    struct Binomial {
      vector<Mint> f{1}, g{1}; // factorials and inverse factorials
      Mint C(i32 n, i32 r) {
        if (r < 0 || r > n)
          return {};
        if (const i32 old{static_cast<i32>(f.size())}; n >= old) {
          const i32 len{max(n + 1, 2 * old)};
          f.resize(len), g.resize(len);
          for (i32 i{old}; i < len; ++i)
            f[i] = f[i - 1] * i;
          g[len - 1] = f[len - 1].inv();
          for (i32 i{len - 1}; i > old; --i)
            g[i - 1] = g[i] * i;
        }
        return f[n] * g[r] * g[n - r];
      }
    } binom;

    // ---------- NTT: multiply polynomials in O(n log n) ----------
    namespace ntt {
    vector<Mint> rt{0, 1}; // cached roots of unity

    vector<Mint> convolve(vector<Mint> a, vector<Mint> b) {
      if (a.empty() || b.empty())
        return {};
      const size_t need{a.size() + b.size() - 1};
      if (min(a.size(), b.size()) <=
          40) { // small input: simple O(n*m) is faster
        vector<Mint> c(need);
        for (size_t i{}; i < a.size(); ++i)
          for (size_t j{}; j < b.size(); ++j)
            c[i + j] += a[i] * b[j];
        return c;
      }
      const i32 n{static_cast<i32>(bit_ceil(need))}; // next power of two
      assert(n <= (1 << 23));                        // limit of this modulus
      while (static_cast<i32>(rt.size()) < n) {      // extend the root table
        const i32 h{static_cast<i32>(rt.size())};
        const Mint z{Mint{3}.pow((MOD - 1) / (2 * h))}; // 3 is a primitive root
        rt.resize(2 * h);
        for (i32 i{h / 2}; i < h; ++i)
          rt[2 * i] = rt[i], rt[2 * i + 1] = rt[i] * z;
      }
      a.resize(n), b.resize(n);
      auto dif =
          [n](vector<Mint> &p) { // forward transform, output bit-reversed
            for (i32 h{n / 2}; h; h /= 2)
              for (i32 s{}; s < n; s += 2 * h)
                for (i32 j{}; j < h; ++j) {
                  const Mint u{p[s + j]}, v{p[s + h + j]};
                  p[s + j] = u + v, p[s + h + j] = (u - v) * rt[h + j];
                }
          };
      dif(a), dif(b);
      for (i32 i{}; i < n; ++i)
        a[i] *= b[i];               // pointwise product
      for (i32 h{1}; h < n; h *= 2) // transform back
        for (i32 s{}; s < n; s += 2 * h)
          for (i32 j{}; j < h; ++j) {
            const Mint u{a[s + j]}, v{a[s + h + j] * rt[h + j]};
            a[s + j] = u + v, a[s + h + j] = u - v;
          }
      rng::reverse(a.begin() + 1, a.end()); // fixes index order of the inverse
      a.resize(need);
      const Mint inv_n{Mint{n}.inv()};
      for (auto &x : a)
        x *= inv_n;
      return a;
    }
    vector<Mint>
    product(vector<vector<Mint>> p) { // multiply many polynomials, pair by pair
      if (p.empty())
        return {1};
      for (size_t i{}; i + 1 < p.size(); i += 2)
        p.push_back(convolve(std::move(p[i]), std::move(p[i + 1])));
      return p.back();
    }
    } // namespace ntt

    // ---------- union-find: p[x] < 0 means x is a root of size -p[x]
    // ----------
    struct DSU {
      vector<i32> p;
      i32 groups; // number of components
      explicit DSU(i32 n) : p(n, -1), groups{n} {}
      i32 find(i32 x) {
        return p[x] < 0 ? x : p[x] = find(p[x]);
      } // path compression
      i32 size(i32 x) { return -p[find(x)]; }
      bool unite(i32 a, i32 b) {
        a = find(a), b = find(b);
        if (a == b)
          return false;
        if (p[a] > p[b])
          swap(a, b); // attach smaller to larger
        p[a] += p[b], p[b] = a, --groups;
        return true;
      }
    };

    // ---------- Fenwick tree: point add, range sum, 0-indexed ----------
    template <class T> struct Fenwick {
      vector<T> t;
      explicit Fenwick(i32 n) : t(n + 1) {}
      void add(i32 i, T x) {
        for (++i; i < static_cast<i32>(t.size()); i += i & -i)
          t[i] += x;
      }
      T sum(i32 r) const {
        T s{};
        for (; r > 0; r -= r & -r)
          s += t[r];
        return s;
      } // [0, r)
      T sum(i32 l, i32 r) const { return sum(r) - sum(l); } // [l, r)
    };

    // ---------- segment tree: point set, range query on [l, r) ----------
    template <class T, class Op> struct SegTree {
      i32 n;
      T id; // identity: 0 for sum, INF for min
      Op op;
      vector<T> t;
      SegTree(i32 size, T identity, Op f)
          : n{size}, id{identity}, op{f}, t(2 * size, identity) {}
      void set(i32 i, T x) {
        for (t[i += n] = x; i >>= 1;)
          t[i] = op(t[2 * i], t[2 * i + 1]);
      }
      T query(i32 l, i32 r) const {
        T a{id}, b{id}; // left and right parts, kept in order
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
          if (l & 1)
            a = op(a, t[l++]);
          if (r & 1)
            b = op(t[--r], b);
        }
        return op(a, b);
      }
    };

    // ---------- shortest paths: weights >= 0, INF = unreachable ----------
    using Graph = vector<vector<pair<i32, i64>>>; // g[u] = {(v, weight)}
    vector<i64> dijkstra(const Graph &g, i32 src) {
      vector<i64> d(g.size(), INF);
      priority_queue<pair<i64, i32>, vector<pair<i64, i32>>, greater<>> pq;
      d[src] = 0, pq.emplace(0, src);
      while (!pq.empty()) {
        const auto [du, u]{pq.top()};
        pq.pop();
        if (du > d[u])
          continue; // outdated entry
        for (const auto &[v, w] : g[u])
          if (chmin(d[v], du + w))
            pq.emplace(d[v], v);
      }
      return d;
    }

    // ---------- linear sieve: primes and fast factorisation up to n ----------
    struct Sieve {
      vector<i32> spf, primes; // spf[x] = smallest prime factor of x
      explicit Sieve(i32 n) : spf(n + 1) {
        for (i32 i{2}; i <= n; ++i) {
          if (!spf[i])
            spf[i] = i, primes.push_back(i);
          for (const i32 p : primes) {
            if (p > spf[i] || i64{i} * p > n)
              break;
            spf[i * p] = p;
          }
        }
      }
      bool is_prime(i32 x) const { return x > 1 && spf[x] == x; }
      vector<pair<i32, i32>> factorize(i32 x) const { // (prime, exponent)
        vector<pair<i32, i32>> f;
        while (x > 1) {
          const i32 p{spf[x]};
          i32 e{};
          for (; x % p == 0; x /= p)
            ++e;
          f.emplace_back(p, e);
        }
        return f;
      }
    };

    // ---------- Red-White Fence ----------
    [[gnu::always_inline]] inline void solve(void) noexcept {
      const i32 n{read()}, k{read()};
      auto white{read_vec(n)};
      const auto red{read_vec(k)};
      rng::sort(white);

      vector<vector<Mint>>
          ways; // ways[i][w]: fences using red[i] and w white boards
      for (const i32 b : red) {
        i32 once{}, slots{};
        // group equal white lengths that are shorter than the red board
        for (auto &&group :
             rng::subrange{white.begin(), rng::lower_bound(white, b)} |
                 vw::chunk_by(rng::equal_to{})) {
          if (rng::distance(group) == 1)
            ++once; // one board: left or right side
          else
            slots += 2; // two or more: each side is optional
        }
        vector<Mint> single(once + 1), paired(slots + 1);
        for (Mint pw{1}; i32 j : vw::iota(0, once + 1))
          single[j] = binom.C(once, j) * pw, pw *= 2;
        for (i32 j : vw::iota(0, slots + 1))
          paired[j] = binom.C(slots, j);
        ways.push_back(ntt::convolve(std::move(single), std::move(paired)));
      }

      for (i32 q{read()}; q--;) {
        const i64 x{read<i64>()}; // wanted perimeter (even)
        Mint ans{};
        for (auto &&[b, w] : vw::zip(red, ways))
          if (const i64 used{x / 2 - b - 1}; used >= 0 && used < ssize(w))
            ans += w[used];
        std::println("{}", ans);
      }
    }

    signed main() {
      ios::sync_with_stdio(false); // fast input
      cin.tie(nullptr);
      cout.tie(nullptr);
      i32 t{1};
      // cin >> t;  // enable for multiple test cases
      while (t--)
        solve();
    }
    for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
      if (l & 1)
        a = op(a, t[l++]);
      if (r & 1)
        b = op(t[--r], b);
    }
    return op(a, b);
  }
};

using Graph = vector<vector<pair<i32, i64>>>; // g[u] = {(v, weight)}
vector<i64> dijkstra(const Graph &g,
                     i32 src) { // weights >= 0, INF = unreachable
  vector<i64> d(g.size(), INF);
  priority_queue<pair<i64, i32>, vector<pair<i64, i32>>, greater<>> pq;
  d[src] = 0, pq.emplace(0, src);
  while (!pq.empty()) {
    const auto [du, u]{pq.top()};
    pq.pop();
    if (du > d[u])
      continue; // stale entry
    for (const auto &[v, w] : g[u])
      if (chmin(d[v], du + w))
        pq.emplace(d[v], v);
  }
  return d;
}

struct Sieve {             // linear sieve up to n
  vector<i32> spf, primes; // spf[x] = smallest prime factor
  explicit Sieve(i32 n) : spf(n + 1) {
    for (i32 i{2}; i <= n; ++i) {
      if (!spf[i])
        spf[i] = i, primes.push_back(i);
      for (const i32 p : primes) {
        if (p > spf[i] || i64{i} * p > n)
          break;
        spf[i * p] = p;
      }
    }
  }
  bool is_prime(i32 x) const { return x > 1 && spf[x] == x; }
  vector<pair<i32, i32>> factorize(i32 x) const { // (prime, exponent)
    vector<pair<i32, i32>> f;
    for (; x > 1;) {
      const i32 p{spf[x]};
      i32 e{};
      for (; x % p == 0; x /= p)
        ++e;
      f.emplace_back(p, e);
    }
    return f;
  }
};

// Red-White Fence
[[gnu::always_inline]] inline void solve(void) noexcept {
  const i32 n{read()}, k{read()};
  auto w{read_vec(n)};
  const auto red{read_vec(k)};
  rng::sort(w);
  vector<vector<Mint>>
      ways; // ways[i][c]: fences with red[i] and c white boards
  for (const i32 b : red) {
    i32 once{}, slots{}; // lengths below b: a single board / two or more boards
    for (i32 i{}, j{}; i < n && w[i] < b; i = j) {
      for (j = i; j < n && w[j] == w[i]; ++j)
        ;
      if (j - i == 1)
        ++once;
      else
        slots += 2;
    }
    vector<Mint> x(once + 1), y(slots + 1);
    Mint pw{1};
    for (i32 j{}; j <= once; ++j, pw *= 2)
      x[j] = binom.C(once, j) * pw;
    for (i32 j{}; j <= slots; ++j)
      y[j] = binom.C(slots, j);
    ways.push_back(ntt::convolve(std::move(x), std::move(y)));
  }
  for (i32 q{read()}; q--;) {
    const i64 x{read<i64>()}; // perimeter
    Mint ans{};
    for (i32 i{}; i < k; ++i)
      if (const i64 u{x / 2 - red[i] - 1}; u >= 0 && u < len(ways[i]))
        ans += ways[i][u];
    std::println("{}", ans);
  }
}

signed main() {
  ios::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr); // fast I/O
  solve(); // for many tests: i32 t{read()}; while (t--) solve();
}
