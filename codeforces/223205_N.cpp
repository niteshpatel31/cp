#include <bits/stdc++.h>
#include <cstdlib>

#define int int32_t
constexpr char END{'\n'};
using ll = int64_t;
using ull = uint64_t;
using uint = uint32_t;

using namespace std;

void solve(void) {
  int n;
  cin >> n;
  char ch;
  cin >> ch;
  while (n--)
    cout << ch << ' ';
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
