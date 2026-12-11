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
  ull n{}, x{}, num{}, prev{};
  cin >> n >> x;
  string s(n, '-');
  cin >> prev;
  bool ans{true};
  for (ull i{1}; i < n; ++i) {
    cin >> num;
    if (ans && num < prev) {
      if (num == 1 && num * x >= prev) {
        s[i] = '*';
        num *= x;
      } else if (num + x >= prev) {
        s[i] = '+';
        num += x;
      } else if (num * x >= prev) {
        s[i] = '*';
        num *= x;
      } else {
        ans = false;
      }
    }
    prev = num;
  }
  cout << (ans ? s : "-1") << END;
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
