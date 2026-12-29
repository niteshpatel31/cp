#include <cstdlib>

#pragma GCC optimize("O3,unroll-loops")
#include <bits/stdc++.h>
#include <cassert>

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
constexpr i32 len(const auto &v) { return static_cast<i32>(v.size()); }

template <u32 M> struct ModInt;

inline int next_byte() {
  static char buf[1 << 16];
  static size_t pos{}, size{};
  if (pos == size) {
    size = fread(buf, 1, sizeof buf, stdin), pos = 0;
    if (!size)
      return EOF;
  }
  return buf[pos++];
}
inline int next_visible() {
  int c{next_byte()};
  while (c != EOF && c <= ' ')
    c = next_byte();
  return c;
}
template <class T = i32> T read() {
  if constexpr (is_same_v<T, string>) {
    string s;
    for (int c{next_visible()}; c > ' '; c = next_byte())
      s += static_cast<char>(c);
    return s;
  } else if constexpr (is_same_v<T, char>) {
    return static_cast<char>(next_visible());
  } else if constexpr (is_floating_point_v<T>) {
    const string s{read<string>()};
    T x{};
    from_chars(s.data(), s.data() + s.size(), x);
    return x;
  } else {
    int c{next_visible()};
    const bool negative{c == '-'};
    if (negative)
      c = next_byte();
    u128 wide{};
    u64 x{};
    if constexpr (sizeof(T) > 8) {
      for (; c >= '0' && c <= '9'; c = next_byte())
        wide = wide * 10 + static_cast<u32>(c - '0');
      return static_cast<T>(negative ? -wide : wide);
    } else {
      for (; c >= '0' && c <= '9'; c = next_byte())
        x = x * 10 + static_cast<u32>(c - '0');
      return static_cast<T>(negative ? -x : x);
    }
  }
}
template <class T = i32> vector<T> read_vec(i32 n) {
  vector<T> v(n);
  for (auto &&x : v)
    x = read<T>();
  return v;
}

struct Writer {
  FILE *file;
  char buf[1 << 16];
  size_t pos{};
  explicit Writer(FILE *f) : file{f} {}
  ~Writer() { flush(); }
  void flush() {
    fwrite(buf, 1, pos, file);
    fflush(file);
    pos = 0;
  }
  void put(char c) {
    if (pos == sizeof buf)
      flush();
    buf[pos++] = c;
  }
  void put(string_view s) {
    for (const char c : s)
      put(c);
  }
  void put(const char *s) { put(string_view{s}); }
  void put(const string &s) { put(string_view{s}); }
  void put(same_as<bool> auto b) { put(b ? '1' : '0'); }
  template <class T>
    requires((integral<T> && !same_as<T, bool> && !same_as<T, char>) ||
             same_as<T, i128> || same_as<T, u128>)
  void put(T x) {
    using U = conditional_t<(sizeof(T) > 8), u128, u64>;
    U u{static_cast<U>(x)};
    if constexpr (T(-1) < T(0))
      if (x < 0)
        put('-'), u = -u;
    char digits[40];
    i32 n{};
    do
      digits[n++] = static_cast<char>('0' + static_cast<i32>(u % 10));
    while (u /= 10);
    while (n)
      put(digits[--n]);
  }
  void put(floating_point auto x) {
    char s[64];
    snprintf(s, sizeof s, "%.12Lg", static_cast<long double>(x));
    put(string_view{s});
  }
  template <u32 M> void put(ModInt<M> x) { put(x.v); }
  void line(const auto &x) { put(x), put('\n'); }
} out{stdout};

#ifdef LOCAL
Writer err{stderr};
void dbg_one(const auto &x) {
  if constexpr (requires { err.put(x); })
    err.put(x), err.put(' ');
  else if constexpr (requires {
                       tuple_size<remove_cvref_t<decltype(x)>>{}.value;
                     }) {
    err.put("( ");
    apply([](const auto &...e) { (dbg_one(e), ...); }, x);
    err.put(") ");
  } else {
    err.put("[ ");
    for (const auto &e : x)
      dbg_one(e);
    err.put("] ");
  }
}
#define dbg(...)                                                               \
  [](const auto &...a) {                                                       \
    err.put("[" #__VA_ARGS__ "] = ");                                          \
    (dbg_one(a), ...);                                                         \
    err.line("");                                                              \
    err.flush();                                                               \
  }(__VA_ARGS__)
#else
#define dbg(...) ((void)0)
#endif

void print_vec(auto &&r) {
  for (bool first{true}; auto &&x : r) {
    if (!first)
      out.put(' ');
    first = false;
    if constexpr (is_same_v<rng::range_value_t<decltype(r)>, bool>)
      out.put(static_cast<bool>(x));
    else
      out.put(x);
  }
  out.put('\n');
}
void yes_no(bool ok) { out.line(ok ? "YES" : "NO"); }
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

constexpr i64 floor_div(i64 a, i64 b) {
  return a / b - (a % b != 0 && (a < 0) != (b < 0));
}
constexpr i64 ceil_div(i64 a, i64 b) {
  return a / b + (a % b != 0 && (a < 0) == (b < 0));
}
i64 first_true(i64 lo, i64 hi, auto pred) {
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
struct SafeHash {

  size_t operator()(u64 x) const {
    static const u64 seed{static_cast<u64>(
        chrono::steady_clock::now().time_since_epoch().count())};
    x += seed + 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
  }
};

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
  constexpr ModInt inv() const { return pow(M - 2); }
};
constexpr u32 MOD{998244353};
using Mint = ModInt<MOD>;

struct Binomial {
  vector<Mint> f{1}, g{1};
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

namespace ntt {
vector<Mint> rt{0, 1};
vector<Mint> convolve(vector<Mint> a, vector<Mint> b) {
  if (a.empty() || b.empty())
    return {};
  const size_t need{a.size() + b.size() - 1};
  if (min(a.size(), b.size()) <= 40) {
    vector<Mint> c(need);
    for (size_t i{}; i < a.size(); ++i)
      for (size_t j{}; j < b.size(); ++j)
        c[i + j] += a[i] * b[j];
    return c;
  }
  const i32 n{static_cast<i32>(bit_ceil(need))};
  assert(n <= 1 << 23);
  while (len(rt) < n) {
    const i32 h{len(rt)};
    const Mint z{Mint{3}.pow((MOD - 1) / (2 * h))};
    rt.resize(2 * h);
    for (i32 i{h / 2}; i < h; ++i)
      rt[2 * i] = rt[i], rt[2 * i + 1] = rt[i] * z;
  }
  a.resize(n), b.resize(n);
  auto dif = [n](vector<Mint> &p) {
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
      for (i32 j{}; j < h; ++j) {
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
vector<Mint> product(vector<vector<Mint>> p) {
  if (p.empty())
    return {1};
  for (size_t i{}; i + 1 < p.size(); i += 2)
    p.push_back(convolve(std::move(p[i]), std::move(p[i + 1])));
  return p.back();
}
} // namespace ntt

struct DSU {
  vector<i32> p;
  i32 groups;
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

template <class T> struct Fenwick {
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
  }
  T sum(i32 l, i32 r) const { return sum(r) - sum(l); }
};

template <class T, class Op> struct SegTree {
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
    for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
      if (l & 1)
        a = op(a, t[l++]);
      if (r & 1)
        b = op(t[--r], b);
    }
    return op(a, b);
  }
};

using Graph = vector<vector<pair<i32, i64>>>;
vector<i64> dijkstra(const Graph &g, i32 src) {
  vector<i64> d(g.size(), INF);
  priority_queue<pair<i64, i32>, vector<pair<i64, i32>>, greater<>> pq;
  d[src] = 0, pq.emplace(0, src);
  while (!pq.empty()) {
    const auto [du, u]{pq.top()};
    pq.pop();
    if (du > d[u])
      continue;
    for (const auto &[v, w] : g[u])
      if (chmin(d[v], du + w))
        pq.emplace(d[v], v);
  }
  return d;
}

struct Sieve {
  vector<i32> spf, primes;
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
  vector<pair<i32, i32>> factorize(i32 x) const {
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

constexpr char brick{'#'}, cell{'.'};
[[gnu::always_inline]] inline constexpr void solve() noexcept {
  i32 n{}, m{};
  cin >> n >> m; // n layers, each of width m

  char **arr = new char *[n];
  for (i32 i{}; i < n; ++i)
    arr[i] = new char[m];

  i32 *cnt = new i32[n]{};
  i32 *order = new i32[n];
  for (i32 i{}; i < n; ++i) {
    order[i] = i;
    for (i32 j{}; j < m; ++j) {
      cin >> arr[i][j];
      if (arr[i][j] == brick)
        ++cnt[i];
    }
  }

  sort(order, order + n, [&](i32 a, i32 b) { return cnt[a] > cnt[b]; });

  bool ans{true};
  for (i32 k{}; k + 1 < n && ans; ++k) {
    const i32 below{order[k]}, above{order[k + 1]};
    for (i32 j{}; j < m; ++j) {
      if (arr[above][j] == brick && arr[below][j] != brick) {
        ans = false;
        break;
      }
    }
  }

  println("{}", (ans ? "YES" : "NO"));

  for (i32 i{}; i < n; ++i)
    delete[] arr[i];
  delete[] arr;
  delete[] cnt;
  delete[] order;
  return;
}

signed main() {
  i32 t{};
  cin >> t;
  while (t--)
    solve();
  return EXIT_SUCCESS;
}
