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

void solve(void) noexcept {
  ull n{}, x{}, y{};
  cin >> n >> x >> y;
  --x;
  --y;
  if (x > y)
    swap(x, y);
  vector<vector<int>> mat(n, vector<int>(n, -1));
  for (size_t i{}; i < n; ++i) {
    for (ull j{}; j < n; ++j) {
      if (y == j) {
        mat[i][j] = mat[i][x];
        cin >> mat[i][x];
      } else
        cin >> mat[i][j];
    }
  }

  for (ull i{}; i < n; ++i)
    swap(mat[x][i], mat[y][i]);

  for (size_t i{}; i < n; ++i) {
    for (ull j{}; j < n; ++j)
      cout << mat[i][j] << ' ';
    cout << END;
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
