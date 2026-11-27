#include <bits/stdc++.h>

#define YES "YES"
#define NO "NO"
#define ENDL '\n';
using ll = long long;
using ull = unsigned long long;
using namespace std;

void solve(int n) {
  if (n == 0)
    return;
  solve(n - 1);
  cout << n << '\n';
}

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int t{};
  std::cin >> t;
  solve(t);

  return EXIT_SUCCESS;
}
