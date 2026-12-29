#include <bits/stdc++.h>
#include <climits>
#include <cstdlib>
#include <print>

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
constexpr int MOD{1000000007};

using namespace std;
//
// void solve(void) noexcept {
//   srand(time(nullptr));
//
//   vector<int> arr(SHRT_MAX);
//   for (int i{}; i < SHRT_MAX; ++i)
//     arr[i] = rand() % SHRT_MAX + 1;
//
//   for (int i{}; i < SHRT_MAX; ++i) {
//     if (arr[i] > MOD) [[unlikely]]
//       arr[i] %= MOD;
//   }
//
//   println("{}", arr);
//
//   return;
// }

signed main() {
  // ios::sync_with_stdio(false);
  // cin.tie(nullptr);
  // cout.tie(nullptr);

  // int t{};
  // cin >> t;
  // while (t--)
  // solve();
  uint64_t t{};
  cin >> t;
  cout << (uint64_t(1) << t);
  return EXIT_SUCCESS;
}
