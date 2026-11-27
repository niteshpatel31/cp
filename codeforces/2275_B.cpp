#include <bits/stdc++.h>

#define YES "YES"
#define NO "NO"
#define ENDL '\n';
using ll = long long;
using ull = unsigned long long;

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);


  ll t{};
  std::cin >> t;
  std::vector<int> vec(t, 0);
  int it{0};
  for (int &x : vec)
    x = ++it;
  char ch;
  it = 0, t = 0;
  std::unordered_set<int> stack;
  stack.reserve(t / 2);
  for (const int x : vec) {
    std::cin >> ch;
    switch (ch) {
    case '1':
      stack.insert(x);
      break;
    case '2':
      ++it;
      break;
    case '3':
      ++t;
      break;
    }
  }
  it = vec.size() - it - t;
  std::cout << it << '\n';
  for (const int x : vec)
    if (!stack.count(x))
      std::cout << x << ' ';

  std::cout << '\n';
  return EXIT_SUCCESS;
}
