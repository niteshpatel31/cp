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

[[gnu::always_inline]] inline bool check(int n) noexcept {
  size_t idx{};
  auto s{bitset<31>(n).to_string()};
  for (size_t i{}; i < s.size(); ++i)
    if (s[i] == '1') {
      idx = i;
      break;
    }
  for (int i{0}; idx < s.size() / 2; ++idx)
    if (s[idx] != s[s.size() - ++i])
      return false;

  return n % 2 ? true : false;
}

[[gnu::always_inline]] inline void solve(void) noexcept {
  int n{};
  cin >> n;
  cout << (check(n) ? yes : no);
  return;
}

signed main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  cout.tie(nullptr);

  solve();
  return EXIT_SUCCESS;
}
