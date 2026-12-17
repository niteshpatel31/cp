#include <bits/stdc++.h>
#include <climits>
#include <cstdint>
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
  uint n{}, k{};
  cin >> n >> k;
  vector<uint> arr(n);
  --n;
  cin >> arr[0];
  for (size_t i{1}; i < arr.size(); ++i) {
    cin >> arr[i];
    arr[i] += arr[i - 1];
  }

  uint min_sum{UINT32_MAX}, ans{1};
  for (size_t i{k - 1}; i < arr.size(); ++i) {
    uint current_sum = arr[i] - (i >= k ? arr[i - k] : 0);
    if (current_sum < min_sum) {
      min_sum = current_sum;
      ans = i - k + 2;
    }
  }
  cout << ans << END;

  return;
}

signed main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  cout.tie(nullptr);

  solve();
  return EXIT_SUCCESS;
}
