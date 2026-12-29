#include <cstdint>
#include <cstdlib>
#include <fmt/base.h>

#include <chrono>

using namespace fmt;

uint64_t bin_pow(uint64_t base, uint64_t exp) {
  if (!exp || base == 1)
    return 1;
  uint64_t res{bin_pow(base, exp / 2)};
  return res * res * (exp % 2 ? base : 1);
}

uint64_t bin_pow_safe(uint64_t base, uint64_t exp) {
  uint64_t res{1ul};
  while (exp > 0) {
    if (exp & 1)
      res *= base;
    base *= base;
    exp >>= 1;
  }
  return res;
}

uint64_t pow(uint64_t base, uint64_t exp) noexcept {
  if (base == 1 || !exp)
    return 1;
  uint64_t ans{1};
  while (exp--)
    ans *= base;
  return ans;
}

int main() {
  uint64_t base{2}, exp{50};
  scanf("%lu %lu", &base, &exp);
  println("bin_pow_safe({0}, {1}) -> {2}", base, exp, bin_pow_safe(base, exp));
  println("bin_pow({0}, {1}) -> {2}", base, exp, bin_pow(base, exp));
  println("pow({0}, {1}) -> {2}", base, exp, pow(base, exp));
  return EXIT_SUCCESS;
}
