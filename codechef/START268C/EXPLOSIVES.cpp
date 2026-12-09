#include <bits/stdc++.h>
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
  int n, m;
  cin >> n >> m;

  vector<int> a(n), b(m);
  for (int &x : a)
    cin >> x;
  for (int &x : b)
    cin >> x;

  sort(a.begin(), a.end());
  sort(b.rbegin(), b.rend());

  ll total_power = 0, best_gain = 0;
  for (int k = 1; k <= m; ++k) {
    ll x = b[k - 1];
    total_power += x;
    ll prefix_count = upper_bound(a.begin(), a.end(), x) - a.begin();
    best_gain = max(best_gain, prefix_count - x);

    if (total_power + best_gain >= n) {
      cout << k << '\n';
      return;
    }
  }

  cout << -1 << '\n';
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
