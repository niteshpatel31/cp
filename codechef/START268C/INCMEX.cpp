#include <bits/stdc++.h>
#include <climits>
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
constexpr ull MOD{998244353};

using namespace std;
[[gnu::always_inline]] inline void solve(void) noexcept {
  ll n{}, mx{}, num{}, prev{LLONG_MAX}, current{};
  cin >> n;
  while (n--) {
    cin >> num;
    if (prev <= num)
      ++current;
    else {
      mx = (mx + (current * (current + 1)) / 2) % MOD % MOD;
      current = 1;
    }
    prev = num;
  }
  mx = (mx + (current * (current + 1)) / 2) % MOD % MOD;
  cout << mx << END;
  return;
}

signed main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  cout.tie(nullptr);

  int t{};
  cin >> t;
  while (t--)
    solve();
  return EXIT_SUCCESS;
}
