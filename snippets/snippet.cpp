// Codeforces template: GNU G++23 (CF compiles with -std=c++23 -O2), GCC + PBDS.
// Local debugging: g++ -std=c++23 -O2 -DLOCAL -g -fsanitize=address,undefined
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/priority_queue.hpp>
#include <ext/pb_ds/tree_policy.hpp>

#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC optimize("O3,unroll-loops")
#endif

// Optional: uncomment ONLY when the target CPU is guaranteed to support AVX2.
// #define ENABLE_AVX2
#if defined(__GNUC__) && !defined(__clang__) && defined(__x86_64__) &&         \
    defined(ENABLE_AVX2)
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#endif

using namespace std;
namespace rng = std::ranges;
namespace vw = std::views;
namespace pbds = __gnu_pbds;

using i8 = int8_t;
using u8 = uint8_t;
using i16 = int16_t;
using u16 = uint16_t;
using i32 = int32_t;
using u32 = uint32_t;
using i64 = int64_t;
using u64 = uint64_t;
using i128 = __int128_t;
using u128 = __uint128_t;

constexpr i64 INF = (1LL << 62);
constexpr u32 MOD = 1'000'000'007U;   // Default modular arithmetic.
constexpr u32 NTT_MOD = 998'244'353U; // NTT-friendly prime; primitive root = 3.
constexpr i32 len(const auto &x) { return static_cast<i32>(x.size()); }
template <u32 M> struct ModInt;
using Mint = ModInt<MOD>;
using NTTMint = ModInt<NTT_MOD>;

// ============================================================================
// Fast input
// ============================================================================
// For interactive problems, define INTERACTIVE before this section; the
// scanner then reads directly from getchar() instead of using fread().
namespace fastio {
inline int get_byte() {
#ifdef INTERACTIVE
  return getchar();
#else
  static char buffer[1 << 16];
  static size_t pos = 0, size = 0;
  if (pos == size) {
    size = fread(buffer, 1, sizeof(buffer), stdin);
    pos = 0;
    if (size == 0)
      return EOF;
  }
  return static_cast<unsigned char>(buffer[pos++]);
#endif
}

inline int skip_blanks() {
  int c = get_byte();
  while (c != EOF && c <= ' ')
    c = get_byte();
  return c;
}

template <class T = i32> T read() {
  if constexpr (same_as<T, string>) {
    string s;
    int c = skip_blanks();
    while (c != EOF && c > ' ') {
      s.push_back(static_cast<char>(c));
      c = get_byte();
    }
    return s;
  } else if constexpr (same_as<T, char>) {
    const int c = skip_blanks();
    return c == EOF ? '\0' : static_cast<char>(c);
  } else if constexpr (is_floating_point_v<T>) {
    const string s = read<string>();
    char *end = nullptr;
    const long double value = strtold(s.c_str(), &end);
    return static_cast<T>(value);
  } else {
    static_assert(is_integral_v<T> || same_as<T, i128> || same_as<T, u128>,
                  "read<T>() supports integral, __int128, string, char and "
                  "floating-point types");
    // 64-bit accumulator unless T really is 128-bit.
    using U = conditional_t<(sizeof(T) > 8), u128, u64>;
    int c = skip_blanks();
    assert(c != EOF);
    const bool negative = (c == '-');
    if (c == '-' || c == '+')
      c = get_byte();
    U value = 0;
    for (; c >= '0' && c <= '9'; c = get_byte())
      value = value * 10 + static_cast<u32>(c & 15);
    return static_cast<T>(negative ? U{0} - value : value);
  }
}

template <class T = i32> vector<T> read_vec(i32 n) {
  assert(n >= 0);
  if constexpr (same_as<T, bool>) {
    vector<bool> a(static_cast<size_t>(n));
    for (i32 i = 0; i < n; ++i)
      a[static_cast<size_t>(i)] = read<bool>();
    return a;
  } else {
    vector<T> a(static_cast<size_t>(n));
    for (T &x : a)
      x = read<T>();
    return a;
  }
}
} // namespace fastio

using fastio::read;
using fastio::read_vec;

// ============================================================================
// Fast output
// ============================================================================
struct Writer {
  static constexpr size_t CAP = 1 << 16;
  FILE *file;
  char buffer[CAP];
  size_t pos = 0;

  explicit Writer(FILE *f = stdout) : file(f) {}
  Writer(const Writer &) = delete;
  Writer &operator=(const Writer &) = delete;
  ~Writer() { flush(); }

  void flush() {
    if (pos)
      fwrite(buffer, 1, pos, file);
    fflush(file);
    pos = 0;
  }

  void put(char c) {
    if (pos == CAP)
      flush();
    buffer[pos++] = c;
  }

  void put(string_view s) {
    while (!s.empty()) {
      if (pos == CAP)
        flush();
      const size_t k = min(s.size(), CAP - pos);
      memcpy(buffer + pos, s.data(), k);
      pos += k;
      s.remove_prefix(k);
    }
  }
  void put(const string &s) { put(string_view{s}); }
  void put(const char *s) { put(string_view{s}); }
  void put(bool x) { put(x ? '1' : '0'); }

  void put_u64(u64 x) {
    if (CAP - pos < 20)
      flush();
    pos = static_cast<size_t>(to_chars(buffer + pos, buffer + CAP, x).ptr -
                              buffer);
  }

  void put_unsigned(u128 x) {
    if (x <= numeric_limits<u64>::max())
      return put_u64(static_cast<u64>(x));
    char digits[40];
    int n = 0;
    do {
      digits[n++] = static_cast<char>('0' + x % 10);
      x /= 10;
    } while (x);
    while (n)
      put(digits[--n]);
  }

  template <class T>
    requires(is_integral_v<T> && !same_as<T, bool> && !same_as<T, char>)
  void put(T x) {
    if constexpr (sizeof(T) > 8) { // only reachable under gnu++ modes
      put_unsigned(static_cast<u128>(x));
    } else if constexpr (is_signed_v<T>) {
      u64 u = static_cast<u64>(x);
      if (x < 0) {
        put('-');
        u = 0 - u;
      }
      put_u64(u);
    } else {
      put_u64(static_cast<u64>(x));
    }
  }

  void put(i128 x) {
    if (x < 0) {
      put('-');
      put_unsigned(static_cast<u128>(-(x + 1)) + 1);
    } else {
      put_unsigned(static_cast<u128>(x));
    }
  }
  void put(u128 x) { put_unsigned(x); }

  void put(floating_point auto x) {
    char s[64];
    snprintf(s, sizeof(s), "%.15Lg", static_cast<long double>(x));
    put(string_view{s});
  }

  template <u32 M> void put(ModInt<M> x) { put(x.v); }

  template <class T> void line(const T &x) {
    put(x);
    put('\n');
  }
};

inline Writer out{stdout};

void print_vec(const auto &range) {
  bool first = true;
  for (const auto &x : range) {
    if (!first)
      out.put(' ');
    first = false;
    out.put(x);
  }
  out.put('\n');
}
inline void yes_no(bool ok) { out.line(ok ? "YES" : "NO"); }

// ============================================================================
// Debugging (enabled with -DLOCAL)
// ============================================================================
#ifdef LOCAL
inline Writer err{stderr};

template <class T> void debug_one(const T &x) {
  if constexpr (requires { err.put(x); }) {
    err.put(x);
  } else if constexpr (requires { tuple_size<remove_cvref_t<T>>::value; }) {
    err.put('(');
    apply([](const auto &...items) { ((debug_one(items), err.put(' ')), ...); },
          x);
    err.put(')');
  } else if constexpr (ranges::input_range<T>) {
    err.put('[');
    for (const auto &item : x) {
      debug_one(item);
      err.put(' ');
    }
    err.put(']');
  } else {
    err.put("<unprintable>");
  }
}

template <class... Ts> void debug(const char *names, const Ts &...xs) {
  err.put(names);
  err.put(" = ");
  ((debug_one(xs), err.put(" | ")), ...);
  err.put('\n');
  err.flush();
}
#define dbg(...) debug(#__VA_ARGS__, __VA_ARGS__)
#else
template <class... Ts> inline void debug(const char *, const Ts &...) {}
#define dbg(...) ((void)0)
#endif

// ============================================================================
// General helpers
// ============================================================================
template <class T, class U>
  requires requires(U value) { T{value}; }
constexpr bool chmin(T &a, U b) {
  if (b < a) {
    a = static_cast<T>(b);
    return true;
  }
  return false;
}

template <class T, class U>
  requires requires(U value) { T{value}; }
constexpr bool chmax(T &a, U b) {
  if (a < b) {
    a = static_cast<T>(b);
    return true;
  }
  return false;
}

// Preconditions: b != 0 and a != numeric_limits<i64>::min() when b == -1.
constexpr i64 floor_div(i64 a, i64 b) {
  const i64 q = a / b, r = a % b;
  return q - (r != 0 && ((a < 0) != (b < 0)));
}
constexpr i64 ceil_div(i64 a, i64 b) {
  const i64 q = a / b, r = a % b;
  return q + (r != 0 && ((a < 0) == (b < 0)));
}

template <class Pred> i64 first_true(i64 lo, i64 hi, Pred pred) {
  while (lo < hi) {
    const i64 mid = midpoint(lo, hi);
    if (pred(mid))
      hi = mid;
    else
      lo = mid + 1;
  }
  return lo;
}

template <class Pred> i64 last_true(i64 lo, i64 hi, Pred pred) {
  while (lo < hi) {
    const i64 mid = midpoint(lo, hi) + 1;
    if (pred(mid))
      lo = mid;
    else
      hi = mid - 1;
  }
  return lo;
}

template <class T> vector<T> sorted_unique(vector<T> values) {
  ranges::sort(values);
  values.erase(ranges::unique(values).begin(), values.end());
  return values;
}

template <class T> vector<i32> coordinate_compress(const vector<T> &a) {
  vector<T> values = a;
  ranges::sort(values);
  values.erase(ranges::unique(values).begin(), values.end());
  vector<i32> ids;
  ids.reserve(a.size());
  for (const T &x : a)
    ids.push_back(
        static_cast<i32>(ranges::lower_bound(values, x) - values.begin()));
  return ids;
}

// ============================================================================
// Hashing and policy-based data structures (GNU PBDS)
// ============================================================================
// SplitMix64: per-process randomized seed, suitable for adversarial hash keys.
struct SafeHash {
  static u64 seed() noexcept {
    static const u64 value = static_cast<u64>(
        chrono::steady_clock::now().time_since_epoch().count());
    return value;
  }

  static u64 mix(u64 x) noexcept {
    x += seed() + 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
  }

  template <class T>
    requires(is_integral_v<T> || same_as<T, i128> || same_as<T, u128>)
  size_t operator()(T x) const noexcept {
    if constexpr (same_as<T, i128> || same_as<T, u128>) {
      const u128 value = static_cast<u128>(x);
      const u64 low = static_cast<u64>(value);
      const u64 high = static_cast<u64>(value >> 64);
      return static_cast<size_t>(mix(low ^ rotl(high, 29)));
    } else {
      return static_cast<size_t>(mix(static_cast<u64>(x)));
    }
  }

  size_t operator()(string_view s) const noexcept {
    return static_cast<size_t>(mix(static_cast<u64>(hash<string_view>{}(s))));
  }
  size_t operator()(const string &s) const noexcept {
    return (*this)(string_view{s});
  }

  template <class A, class B> size_t operator()(const pair<A, B> &p) const {
    const u64 a = static_cast<u64>((*this)(p.first));
    const u64 b = static_cast<u64>((*this)(p.second));
    return static_cast<size_t>(mix(a ^ rotl(b, 27) ^ 0x517cc1b727220a95ULL));
  }

  template <class T>
    requires(!is_integral_v<T> && !same_as<T, string> &&
             !same_as<T, string_view> && requires(const T &x) { hash<T>{}(x); })
  size_t operator()(const T &x) const noexcept(noexcept(hash<T>{}(x))) {
    return static_cast<size_t>(mix(static_cast<u64>(hash<T>{}(x))));
  }
};

// PBDS chaining table. Same speed class as gp_hash_table, but erase leaves no
// tombstones (gp_hash_table can TLE badly under many insert + erase).
// No count()/contains(): use has(table, key).
template <class K, class V, class Hash = SafeHash, class Eq = equal_to<K>>
using HashMap =
    pbds::cc_hash_table<K, V, Hash, Eq, pbds::direct_mask_range_hashing<>,
                        pbds::hash_standard_resize_policy<
                            pbds::hash_exponential_size_policy<>,
                            pbds::hash_load_check_resize_trigger<true>, true>>;

template <class K, class Hash = SafeHash, class Eq = equal_to<K>>
using HashSet = HashMap<K, pbds::null_type, Hash, Eq>;

// Slightly faster open addressing. ONLY for code that never calls erase().
template <class K, class V>
using InsertOnlyMap = pbds::gp_hash_table<K, V, SafeHash>;

// Reserve on an empty PBDS hash table when the approximate key count is known.
void reserve_hash(auto &table, size_t expected_keys) {
  assert(table.empty());
  table.resize(max<size_t>(8, expected_keys * 2));
}

template <class Table, class Key>
inline bool has(const Table &table, const Key &key) {
  return table.find(key) != table.end();
}

// PBDS order-statistics tree: O(log n) insert / erase / rank / kth.
template <class K, class V = pbds::null_type, class Cmp = less<K>>
using OrderedMap = pbds::tree<K, V, Cmp, pbds::rb_tree_tag,
                              pbds::tree_order_statistics_node_update>;
template <class K, class Cmp = less<K>>
using OrderedSet = OrderedMap<K, pbds::null_type, Cmp>;

// Multiset built from (value, unique_id), since PBDS trees store unique keys.
template <class T, class Cmp = less<T>> struct OrderedMultiset {
  using Key = pair<T, u64>;
  struct KeyCompare {
    bool operator()(const Key &a, const Key &b) const {
      Cmp cmp;
      if (cmp(a.first, b.first))
        return true;
      if (cmp(b.first, a.first))
        return false;
      return a.second < b.second;
    }
  };

  OrderedSet<Key, KeyCompare> tree;
  u64 next_id = 0;

  size_t size() const noexcept { return tree.size(); }
  bool empty() const noexcept { return tree.empty(); }
  void clear() {
    tree.clear();
    next_id = 0;
  }
  void insert(const T &x) { tree.insert({x, next_id++}); }

  bool erase_one(const T &x) {
    auto it = tree.lower_bound({x, 0});
    if (it == tree.end() || Cmp{}(x, it->first) || Cmp{}(it->first, x))
      return false;
    tree.erase(it);
    return true;
  }

  size_t erase_all(const T &x) {
    size_t removed = 0;
    auto it = tree.lower_bound({x, 0});
    while (it != tree.end() && !Cmp{}(x, it->first) && !Cmp{}(it->first, x)) {
      auto current = it++;
      tree.erase(current);
      ++removed;
    }
    return removed;
  }

  size_t count_less(const T &x) const { return tree.order_of_key({x, 0}); }
  size_t order_of_key(const T &x) const { return count_less(x); }
  size_t count(const T &x) const {
    return tree.order_of_key({x, numeric_limits<u64>::max()}) - count_less(x);
  }
  const T &kth_ref(size_t k) const {
    assert(k < size());
    return tree.find_by_order(k)->first;
  }
  T kth(size_t k) const { return kth_ref(k); }
};

// Hybrid map: expected O(1) lookup + O(log n) order statistics.
// Uses two indexes; Cmp-equivalence MUST match equal_to<K> equivalence.
template <class K, class V, class Cmp = less<K>> struct HashOrderMap {
  HashMap<K, V> data;
  OrderedSet<K, Cmp> order;

  size_t size() const noexcept { return data.size(); }
  bool empty() const noexcept { return data.empty(); }
  void clear() {
    data.clear();
    order.clear();
  }
  void reserve(size_t n) { reserve_hash(data, n); }
  bool contains(const K &key) const { return has(data, key); }
  auto find(const K &key) { return data.find(key); }
  auto find(const K &key) const { return data.find(key); }

  V &operator[](const K &key) {
    auto it = data.find(key);
    if (it != data.end())
      return it->second;
    auto [where, inserted] = data.insert(make_pair(key, V{}));
    if (inserted)
      order.insert(key);
    return where->second;
  }

  bool insert(const K &key, const V &value) {
    auto [it, inserted] = data.insert(make_pair(key, value));
    if (inserted)
      order.insert(key);
    return inserted;
  }

  bool erase(const K &key) {
    auto it = data.find(key);
    if (it == data.end())
      return false;
    data.erase(key);
    order.erase(key);
    return true;
  }

  size_t order_of_key(const K &key) const { return order.order_of_key(key); }
  K kth_key(size_t k) const {
    assert(k < size());
    return *order.find_by_order(k);
  }
  V &kth_value(size_t k) { return data.find(kth_key(k))->second; }
  const V &kth_value(size_t k) const { return data.find(kth_key(k))->second; }
};

// Hybrid set: expected O(1) membership + O(log n) rank / kth.
template <class K, class Cmp = less<K>> struct HashOrderSet {
  HashSet<K> data;
  OrderedSet<K, Cmp> order;

  size_t size() const noexcept { return data.size(); }
  bool empty() const noexcept { return data.empty(); }
  void clear() {
    data.clear();
    order.clear();
  }
  void reserve(size_t n) { reserve_hash(data, n); }
  bool contains(const K &key) const { return has(data, key); }

  bool insert(const K &key) {
    const bool inserted = data.insert(key).second;
    if (inserted)
      order.insert(key);
    return inserted;
  }
  bool erase(const K &key) {
    auto it = data.find(key);
    if (it == data.end())
      return false;
    data.erase(key);
    order.erase(key);
    return true;
  }
  size_t order_of_key(const K &key) const { return order.order_of_key(key); }
  K kth(size_t k) const {
    assert(k < size());
    return *order.find_by_order(k);
  }
};

// PBDS pairing heap supports modify(iterator, value), erase(iterator), join().
template <class T, class Cmp = less<T>>
using PairingHeap = pbds::priority_queue<T, Cmp, pbds::pairing_heap_tag>;

// ============================================================================
// Modular arithmetic
// ============================================================================
template <u32 M> struct ModInt {
  static_assert(M > 1 && M < (1U << 31));
  static constexpr u32 mod() noexcept { return M; }

  u32 v = 0;
  constexpr ModInt() = default;
  constexpr ModInt(bool x) : v(static_cast<u32>(x)) {}

  template <class T>
    requires(is_integral_v<T> && !same_as<T, bool> && sizeof(T) <= 8)
  constexpr ModInt(T x) {
    if constexpr (is_signed_v<T>) {
      i64 y = static_cast<i64>(x) % static_cast<i64>(M);
      if (y < 0)
        y += M;
      v = static_cast<u32>(y);
    } else {
      v = static_cast<u32>(static_cast<u64>(x) % M);
    }
  }

  constexpr ModInt(i128 x) {
    i128 y = x % static_cast<i128>(M);
    if (y < 0)
      y += M;
    v = static_cast<u32>(y);
  }
  constexpr ModInt(u128 x) : v(static_cast<u32>(x % M)) {}

  constexpr ModInt &operator+=(ModInt other) {
    v += other.v;
    if (v >= M)
      v -= M;
    return *this;
  }
  constexpr ModInt &operator-=(ModInt other) {
    if (v < other.v)
      v += M;
    v -= other.v;
    return *this;
  }
  constexpr ModInt &operator*=(ModInt other) {
    v = static_cast<u32>(static_cast<u64>(v) * other.v % M);
    return *this;
  }
  constexpr ModInt &operator/=(ModInt other) { return *this *= other.inv(); }
  constexpr ModInt operator-() const { return v ? ModInt(M - v) : ModInt{}; }

  constexpr ModInt &operator++() {
    if (++v == M)
      v = 0;
    return *this;
  }
  constexpr ModInt operator++(int) {
    ModInt old = *this;
    ++*this;
    return old;
  }
  constexpr ModInt &operator--() {
    if (v == 0)
      v = M;
    --v;
    return *this;
  }
  constexpr ModInt operator--(int) {
    ModInt old = *this;
    --*this;
    return old;
  }

  friend constexpr ModInt operator+(ModInt a, ModInt b) { return a += b; }
  friend constexpr ModInt operator-(ModInt a, ModInt b) { return a -= b; }
  friend constexpr ModInt operator*(ModInt a, ModInt b) { return a *= b; }
  friend constexpr ModInt operator/(ModInt a, ModInt b) { return a /= b; }
  friend constexpr bool operator==(ModInt, ModInt) = default;
  friend constexpr auto operator<=>(ModInt, ModInt) = default;

  constexpr ModInt pow(u64 exponent) const {
    ModInt base = *this, result = 1;
    while (exponent) {
      if (exponent & 1ULL)
        result *= base;
      base *= base;
      exponent >>= 1;
    }
    return result;
  }

  // Fermat inverse: M must be prime and *this must be nonzero.
  constexpr ModInt inv() const {
    assert(v != 0);
    return pow(M - 2);
  }
};

// Default combinations table uses MOD = 1e9+7. Requires 0 <= n < MOD.
template <class T> struct Combinations {
  vector<T> fact{T{1}}, inv_fact{T{1}};

  void ensure(i32 n) {
    assert(n >= 0 && static_cast<u32>(n) < T::mod());
    const i32 old = len(fact);
    if (n < old)
      return;

    i32 target = max(n + 1, old * 2);
    if (static_cast<u32>(target) > T::mod())
      target = static_cast<i32>(T::mod());
    fact.resize(static_cast<size_t>(target));
    inv_fact.resize(static_cast<size_t>(target));

    for (i32 i = old; i < target; ++i)
      fact[i] = fact[i - 1] * i;

    inv_fact[target - 1] = fact[target - 1].inv();
    for (i32 i = target - 1; i >= old; --i)
      inv_fact[i - 1] = inv_fact[i] * i;
  }

  T C(i32 n, i32 r) {
    if (r < 0 || r > n)
      return T{0};
    ensure(n);
    return fact[n] * inv_fact[r] * inv_fact[n - r];
  }

  T P(i32 n, i32 r) {
    if (r < 0 || r > n)
      return T{0};
    ensure(n);
    return fact[n] * inv_fact[n - r];
  }
};

inline Combinations<Mint> comb;

// ============================================================================
// Number Theoretic Transform (NTT_MOD only; primitive root 3)
// ============================================================================
namespace ntt {
using value_type = NTTMint;
constexpr u32 MODULUS = NTT_MOD;
constexpr u32 ROOT = 3;
constexpr size_t MAX_SIZE = size_t{1} << 23;
constexpr size_t NAIVE_THRESHOLD = 40;

static_assert((MODULUS - 1) % MAX_SIZE == 0,
              "NTT_MOD must support a 2^23 transform");

void transform(vector<value_type> &a, bool inverse) {
  const i32 n = len(a);
  assert(n > 0 && has_single_bit(static_cast<u32>(n)));
  assert(static_cast<size_t>(n) <= MAX_SIZE);

  // In-place bit-reversal permutation.
  for (i32 i = 1, j = 0; i < n; ++i) {
    i32 bit = n >> 1;
    for (; j & bit; bit >>= 1)
      j ^= bit;
    j ^= bit;
    if (i < j)
      swap(a[i], a[j]);
  }

  // rt[k + j] = w^j for the primitive 2k-th root w. Built once, grown on
  // demand.
  static vector<value_type> rt{0, 1};
  while (len(rt) < n) {
    const i32 k = len(rt);
    const value_type z =
        value_type{ROOT}.pow((MODULUS - 1) / static_cast<u32>(2 * k));
    rt.resize(static_cast<size_t>(2 * k));
    for (i32 i = k / 2; i < k; ++i) {
      rt[2 * i] = rt[i];
      rt[2 * i + 1] = rt[i] * z;
    }
  }

  for (i32 half = 1; half < n; half <<= 1) {
    for (i32 start = 0; start < n; start += 2 * half) {
      for (i32 j = 0; j < half; ++j) {
        const value_type u = a[start + j];
        const value_type v = a[start + j + half] * rt[half + j];
        a[start + j] = u + v;
        a[start + j + half] = u - v;
      }
    }
  }
  // Inverse = forward transform with indices 1..n-1 reversed, then scaled.
  if (inverse)
    reverse(a.begin() + 1, a.end());

  if (inverse) {
    const value_type inv_n = value_type{n}.inv();
    for (value_type &x : a)
      x *= inv_n;
  }
}

vector<value_type> convolve(vector<value_type> a, vector<value_type> b) {
  if (a.empty() || b.empty())
    return {};
  const size_t need = a.size() + b.size() - 1;

  if (min(a.size(), b.size()) <= NAIVE_THRESHOLD) {
    vector<value_type> result(need);
    for (size_t i = 0; i < a.size(); ++i)
      for (size_t j = 0; j < b.size(); ++j)
        result[i + j] += a[i] * b[j];
    return result;
  }

  assert(need <= MAX_SIZE);
  const size_t n = bit_ceil(need);
  a.resize(n);
  b.resize(n);
  transform(a, false);
  transform(b, false);
  for (size_t i = 0; i < n; ++i)
    a[i] *= b[i];
  transform(a, true);
  a.resize(need);
  return a;
}

// Balanced product tree: O(M(N) log k) style polynomial multiplication.
vector<value_type> product(vector<vector<value_type>> polynomials) {
  if (polynomials.empty())
    return {value_type{1}};
  while (polynomials.size() > 1) {
    vector<vector<value_type>> next;
    next.reserve((polynomials.size() + 1) / 2);
    for (size_t i = 0; i + 1 < polynomials.size(); i += 2)
      next.push_back(convolve(move(polynomials[i]), move(polynomials[i + 1])));
    if (polynomials.size() & 1)
      next.push_back(move(polynomials.back()));
    polynomials = move(next);
  }
  return move(polynomials.front());
}
} // namespace ntt

// ============================================================================
// Core data structures
// ============================================================================
struct DSU {
  vector<i32> parent;
  i32 groups;

  explicit DSU(i32 n) : parent(n, -1), groups(n) {}

  i32 find(i32 x) {
    i32 root = x;
    while (parent[root] >= 0)
      root = parent[root];
    while (x != root) {
      const i32 p = parent[x];
      parent[x] = root;
      x = p;
    }
    return root;
  }

  i32 size(i32 x) { return -parent[find(x)]; }

  bool unite(i32 a, i32 b) {
    a = find(a);
    b = find(b);
    if (a == b)
      return false;
    if (parent[a] > parent[b])
      swap(a, b);
    parent[a] += parent[b];
    parent[b] = a;
    --groups;
    return true;
  }
};

template <class T> struct Fenwick {
  i32 n;
  vector<T> bit;

  explicit Fenwick(i32 size = 0) : n(size), bit(size + 1) {}

  // 0-indexed point add; valid index: 0 <= i < n.
  void add(i32 i, const T &delta) {
    assert(0 <= i && i < n);
    for (++i; i <= n; i += i & -i)
      bit[i] += delta;
  }

  // Sum on [0, r); valid endpoint: 0 <= r <= n.
  T prefix_sum(i32 r) const {
    assert(0 <= r && r <= n);
    T result{};
    for (; r > 0; r -= r & -r)
      result += bit[r];
    return result;
  }

  // Sum on [l, r).
  T sum(i32 l, i32 r) const {
    assert(0 <= l && l <= r && r <= n);
    return prefix_sum(r) - prefix_sum(l);
  }

  // Smallest 0-indexed i with prefix_sum(i + 1) >= target.
  // Requires nonnegative point values and target > 0; returns n if absent.
  i32 lower_bound(const T &target) const {
    assert(target > T{});
    i32 pos = 0;
    T accumulated{};
    for (i32 step = static_cast<i32>(bit_floor(static_cast<u32>(n))); step;
         step >>= 1) {
      const i32 next = pos + step;
      if (next <= n && accumulated + bit[next] < target) {
        pos = next;
        accumulated += bit[next];
      }
    }
    return pos;
  }
};

template <class T, class Op> struct SegTree {
  i32 n;
  T identity;
  [[no_unique_address]] Op op;
  vector<T> tree;

  SegTree(i32 size, T id, Op operation)
      : n(size), identity(move(id)), op(move(operation)),
        tree(2 * size, identity) {}

  explicit SegTree(const vector<T> &a, T id, Op operation)
      : n(len(a)), identity(move(id)), op(move(operation)),
        tree(static_cast<size_t>(2) * a.size(), identity) {
    copy(a.begin(), a.end(), tree.begin() + n);
    for (i32 i = n - 1; i > 0; --i)
      tree[i] = op(tree[i << 1], tree[i << 1 | 1]);
  }

  // Point assignment.
  void set(i32 p, const T &value) {
    assert(0 <= p && p < n);
    for (tree[p += n] = value; p >>= 1;)
      tree[p] = op(tree[p << 1], tree[p << 1 | 1]);
  }

  T get(i32 p) const {
    assert(0 <= p && p < n);
    return tree[p + n];
  }

  // Fold on [l, r); operation must be associative and identity valid.
  T query(i32 l, i32 r) const {
    assert(0 <= l && l <= r && r <= n);
    T left = identity, right = identity;
    for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
      if (l & 1)
        left = op(left, tree[l++]);
      if (r & 1)
        right = op(tree[--r], right);
    }
    return op(left, right);
  }
};

// Static idempotent range query, e.g. min/max/gcd; O(1) query, O(n log n)
// build.
template <class T, class Op> struct SparseTable {
  i32 n = 0;
  [[no_unique_address]] Op op;
  vector<vector<T>> table;

  SparseTable(const vector<T> &a, Op operation)
      : n(len(a)), op(move(operation)) {
    if (!n)
      return;
    table.push_back(a);
    for (i32 k = 1; (1 << k) <= n; ++k) {
      const i32 width = 1 << k;
      table.emplace_back(static_cast<size_t>(n - width + 1));
      for (i32 i = 0; i + width <= n; ++i)
        table[k][i] = op(table[k - 1][i], table[k - 1][i + (width >> 1)]);
    }
  }

  T query(i32 l, i32 r) const {
    assert(0 <= l && l < r && r <= n);
    const i32 k = bit_width(static_cast<u32>(r - l)) - 1;
    return op(table[k][l], table[k][r - (1 << k)]);
  }
};

// ============================================================================
// Graph algorithms
// ============================================================================
using Graph = vector<vector<pair<i32, i64>>>;

// Dijkstra: all edge weights must be nonnegative; distances saturate at INF.
vector<i64> dijkstra(const Graph &g, i32 source) {
  assert(0 <= source && source < len(g));
  vector<i64> dist(g.size(), INF);
  priority_queue<pair<i64, i32>, vector<pair<i64, i32>>, greater<>> pq;
  dist[source] = 0;
  pq.emplace(0, source);

  while (!pq.empty()) {
    const auto [du, u] = pq.top();
    pq.pop();
    if (du != dist[u])
      continue;

    for (const auto &[v, w] : g[u]) {
      assert(w >= 0 && 0 <= v && v < len(g));
      if (du <= INF - w && chmin(dist[v], du + w))
        pq.emplace(dist[v], v);
    }
  }
  return dist;
}

// Linear sieve: O(n) time, O(n) memory.
struct Sieve {
  vector<i32> spf;
  vector<i32> primes;

  explicit Sieve(i32 n) : spf(n + 1) {
    primes.reserve(static_cast<size_t>(n) / 10);
    for (i32 i = 2; i <= n; ++i) {
      if (spf[i] == 0) {
        spf[i] = i;
        primes.push_back(i);
      }
      for (i32 p : primes) {
        if (p > spf[i] || static_cast<i64>(i) * p > n)
          break;
        spf[i * p] = p;
      }
    }
  }

  bool is_prime(i32 x) const { return x >= 2 && x < len(spf) && spf[x] == x; }

  vector<pair<i32, i32>> factorize(i32 x) const {
    assert(1 <= x && x < len(spf));
    vector<pair<i32, i32>> factors;
    while (x > 1) {
      const i32 p = spf[x];
      i32 exponent = 0;
      do {
        x /= p;
        ++exponent;
      } while (x % p == 0);
      factors.emplace_back(p, exponent);
    }
    return factors;
  }
};

// ============================================================================
// Solution
// ============================================================================
void solve() {
  // Write the solution here.
}

int main() {
  i32 tests = read<i32>(); // Set to 1 for single-test problems.
  while (tests-- > 0)
    solve();
  out.flush();
  return 0;
}
