#include <bits/stdc++.h>
#include <cstdlib>

#include <queue>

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
  int n{}, num{};
  cin >> n;
  vector<int> q(n);
  size_t idx{};
  multimap<int, int> map;
  for (int i{}; i < n; ++i) {
    cin >> num;
    q[i] = num;
    map.insert({q[i], ++idx});
  }

  sort(q.begin(), q.end());

  for (size_t i{}; i < q.size(); ++i) {
    auto it{map.find(q[i])};
    cout << it->second << ' ';
    map.erase(it);
  }
  cout << END;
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
