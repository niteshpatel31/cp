#include <bits/stdc++.h>
#include <climits>
#include <cstdlib>

#include <algorithm>
#include <functional>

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
[[gnu::always_inline]] constexpr inline bool isPrime(ull n) noexcept {
  if (n <= 1)
    return false;
  if (n <= 3)
    return true;
  if (n % 2 == 0 || n % 3 == 0)
    return false;

  for (ull i{5}; i <= n / i; i += 6)
    if (n % i == 0 || n % (i + 2) == 0)
      return false;

  return true;
}

[[gnu::always_inline]] inline bool isPalindrome(const ull num) noexcept {
  ull temp{num}, rev{};
  while (temp) {
    rev *= 10;
    rev += temp % 10;
    temp /= 10;
  }
  return num == rev ? true : false;
}

void solve(void) noexcept {
  ull n{}, prime{}, max{0ULL}, min{ULONG_LONG_MAX}, palindrome{}, divs{}, num{},
      bestNum{}, maxDivs{};
  cin >> n;
  while (n--) {
    cin >> num;
    divs = 0;
    for (ull d = 1; d <= num / d; ++d)
      if (num % d == 0)
        divs += (d == num / d ? 1 : 2);

    if (divs > maxDivs || (divs == maxDivs && num > bestNum)) {
      maxDivs = divs;
      bestNum = num;
    }

    if (isPrime(num))
      ++prime;
    if (isPalindrome(num))
      ++palindrome;
    if (num < min)
      min = num;
    if (num > max)
      max = num;
  }
  println("The maximum number : {}", max);
  println("The minimum number : {}", min);
  println("The number of prime numbers : {}", prime);
  println("The number of palindrome numbers : {}", palindrome);
  println("The number that has the maximum number of divisors : {}", bestNum);
  return;
}

signed main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  cout.tie(nullptr);

  // int t{};
  // cin >> t;
  // while (t--)
  solve();
  return EXIT_SUCCESS;
}
