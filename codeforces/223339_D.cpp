#include <bits/stdc++.h>

#define YES "YES"
#define NO "NO"
#define ENDL '\n';
using ll = long long;
using ull = unsigned long long;
using namespace std;

void solve(int n) {
  if (n == 0) {
    cout << '\n';
    return;
  }
  solve(n / 10);
  cout << n % 10;
  if (n > 9)
    cout << ' ';
}

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int t{};
  std::cin >> t;
  while (t--) {
    int n;
    cin >> n;
    solve(n);
  }
  return EXIT_SUCCESS;
}
