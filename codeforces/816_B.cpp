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
constexpr int MOD{1000000007};

using namespace std;
static array<int, 200002> arr{};
void solve(void) noexcept {
  arr.fill(0);
  int n{}, k{}, q{}, a{}, b{};
  cin >> n >> k >> q;
  while (n--) {
    cin >> a >> b;
    arr[a] += 1;
    arr[b + 1] -= 1;
  }

  for (size_t i{1}; i < arr.size(); i++)
    arr[i] += arr[i - 1];
  for (size_t i{1}; i < arr.size(); i++) {
    if (arr[i] >= k)
      arr[i] = 1;
    else
      arr[i] = 0;
  }

  for (size_t i{1}; i < arr.size(); i++)
    arr[i] += arr[i - 1];

  while (q--) {
    cin >> a >> b;
    cout << arr[b] - arr[a - 1] << END;
  }

  return;
}

signed main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  cout.tie(nullptr);

  solve();
  return EXIT_SUCCESS;
}
