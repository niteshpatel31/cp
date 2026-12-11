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

void solve(void) noexcept {
  size_t n{}, ans{};
  cin >> n;
  vector<pair<int, int>> mp(n);
  for (size_t i{}; i < n; ++i) {
    cin >> mp[i].first;
    mp[i].second = i + 1;
  }

  sort(mp.begin(), mp.end());

  int prev{1};
  for (size_t i{n}; i > 0; --i) {
    const int nxt{mp[i - 1].second};
    ans += abs(nxt - prev);
    prev = nxt;
  }
  cout << ans << END;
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
