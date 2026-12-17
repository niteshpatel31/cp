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

[[gnu::always_inline]] inline constexpr void solve(void) noexcept {
  int n{}, q{}, l{};
  cin >> n >> q;
  char ch, prev{' '};
  int *pref = new int[n]{};
  cin >> prev;
  for (int i{1}; i < n; ++i) {
    cin >> ch;
    if (ch == 'C' && prev == 'A')
      ++pref[i];
    pref[i] += pref[i - 1];
    prev = ch;
  }
  while (q--) {
    cin >> l >> n;
    cout << pref[n - 1] - pref[l - 1] << END;
  }
  // delete[] pref;
}

signed main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  cout.tie(nullptr);

  // int t{};
  // cin >> t;
  // while (t--)
  solve();
  return EXIT_SUCCESS;
}
