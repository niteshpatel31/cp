#include <bits/stdc++.h>
#include <cstdint>
#include <print>

using u64 = std::int64_t;

u64 gcd(u64 a, u64 b) { return (b == 0) ? a : gcd(b, a % b); }
u64 lcm(u64 a, u64 b) {
  if (a == 0 || b == 0)
    return 0;
  if (a < 0)
    a *= -1;
  if (b < 0)
    b *= -1;
  return ((a / gcd(a, b)) * b);
}
void solve() {
  u64 a{}, b{};
  std::cin >> a >> b;
  std::println("lcm({0}, {1}) -> {2}", a, b, lcm(a, b));
  std::println("gcd({0}, {1}) -> {2}", a, b, gcd(a, b));
  return;
}

int main() {
  int t{};
  std::cin >> t;
  while (t--)
    solve();
  return 0;
}
