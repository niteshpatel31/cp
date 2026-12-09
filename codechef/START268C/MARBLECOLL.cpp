#include <bits/stdc++.h>
#include <cstdlib>

#include <vector>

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
  ull q{}, ans{};
  int mn{INT_MAX / 2};
  cin >> q;
  vector<int> arr(q);
  while (q--)
    cin >> arr[q];
  sort(arr.begin(), arr.end());
  for (int x : arr) {
    if (mn > x) {
      mn = x;
      ans += x;
    } else
      ans += min(mn * 2, x);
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
