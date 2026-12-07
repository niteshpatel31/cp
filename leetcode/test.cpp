#include <bits/stdc++.h>
#include <fmt/base.h>
#include <fmt/format.h>

class Solution {
public:
  std::string convertToTitle(int col) const noexcept {
    std::string s;
    s.reserve(7);
    while (col > 0) {
      s.push_back(col / 26 + 65);
      col /= 26;
    }
    if (col > 0)
      s.push_back(col % 26 + 65);
    std::reverse(s.begin(), s.end());
    return s;
  }
};

int main() {
  Solution sl;
  fmt::println("{}", -3 % 2);
  fmt::println("{}", -4 % 2);
  fmt::println("{}", sl.convertToTitle(701));
  fmt::println("{}", sl.convertToTitle(28));
  fmt::println("{}", sl.convertToTitle(1));
  return EXIT_SUCCESS;
}
bool isPerfectSquare(int num) {
  // Newton-Rapshon Method
  long x = num;
  while (x * x > num) {
    x = (x + (num / x)) / 2;
  }
  if ((x * x) == num) {
    return true;
  } else {
    return false;
  }
}
