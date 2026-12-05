#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <fmt/base.h>
using namespace fmt;

uint64_t bin_pow(uint64_t base, uint64_t exp) {
  if (!exp || base == 1)
    return 1;
  uint64_t res{bin_pow(base, exp / 2)};
				  if (exp % 2) // num is odd
    return res * res * base;
  else
    return res * res;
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
  // [[assume(exp < 64)]];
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

  auto start{std::chrono::steady_clock::now()};
  println("bin_pow_safe({0}, {1}) -> {2}", base, exp, bin_pow_safe(base, exp));
  auto end{std::chrono::steady_clock::now()};
  auto duration{
      std::chrono::duration_cast<std::chrono::microseconds>(end - start)
          .count()};
  println("time take -> {} ms", duration);

  start = {std::chrono::steady_clock::now()};
  println("bin_pow({0}, {1}) -> {2}", base, exp, bin_pow(base, exp));
  end = {std::chrono::steady_clock::now()};
  duration = {std::chrono::duration_cast<std::chrono::microseconds>(end - start)
                  .count()};
  println("time take -> {} ms", duration);

  start = {std::chrono::steady_clock::now()};
  println("pow({0}, {1}) -> {2}", base, exp, pow(base, exp));
  end = {std::chrono::steady_clock::now()};

  duration = {std::chrono::duration_cast<std::chrono::microseconds>(end - start)
                  .count()};
  println("time take -> {} ms", duration);
  return EXIT_SUCCESS;
}
