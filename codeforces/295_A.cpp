#include <bits/stdc++.h>
#include <cstdio>
#include <cstdlib>

using ll = int64_t;
using ull = uint64_t;
using uint = uint32_t;
using ushort = uint16_t;
using byte = int8_t;
using ubyte = uint8_t;
#define int int32_t
#define short int16_t
constexpr char END{'\n'};
constexpr char yes[]{"YES"};
constexpr char no[]{"NO"};
constexpr double MOD{1e9 + 7};

using namespace std;

[[gnu::always_inline]] inline void solve(void) noexcept {
  ll n{}, o{}, q{}, l{}, r{};
  cin >> n >> o >> q;
  vector<ll> arr(n + 2);
  vector<array<int, 3>> ops(o + 1);
  for (ll i{1}; i <= n; ++i)
    cin >> arr[i];

  for (ll i{n}; i > 0; --i) // reducing every value by previous for pref sum
    arr[i] -= arr[i - 1];

  for (int i{1}; i <= o; ++i)
    cin >> ops[i][0] >> ops[i][1] >> ops[i][2];

  // println("ops -> {}", ops);
  vector<ll> op_cnt(o + 2);
  while (q--) {
    cin >> l >> r;
    ++op_cnt[l];
    --op_cnt[r + 1];
  }

  for (ll i{1}; i <= o; ++i) {
    op_cnt[i] += op_cnt[i - 1];
    const auto d{(1LL * op_cnt[i] * ops[i][2])};
    arr[ops[i][0]] += d;
    arr[ops[i][1] + 1] -= d;
  }

  for (size_t i{1}; i < arr.size() - 1; ++i)
    cout << (arr[i] += arr[i - 1]) << ' ';

  return;
}

signed main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  cout.tie(nullptr);

  solve();
  return EXIT_SUCCESS;
}
