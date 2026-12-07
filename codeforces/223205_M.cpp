#include <bits/stdc++.h>
#include <cstdlib>

#include <unordered_set>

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

  int n;
  cin >> n;
  unordered_set<int> set;
  set.reserve(n);
  int num{};
  while (n--) {
    cin >> num;
    set.insert(num);
  }
  cout << set.size();
  return;
}

signed main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  cout.tie(nullptr);
  //
  // int t{};
  // cin >> t;
  // while (t--)
  solve();
  return EXIT_SUCCESS;
}
