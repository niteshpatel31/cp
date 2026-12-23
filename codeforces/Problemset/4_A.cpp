#include <iostream>

#define endl "\n"
int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  unsigned short num;
  std::cin >> num;
  std::cout << (num >= 4 && num % 2 == 0 ? "YES" : "NO");
  exit(EXIT_SUCCESS);
}
