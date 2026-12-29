#include <bits/stdc++.h>
#include <print>

using i32 = int32_t;
using u32 = uint32_t;
using i64 = int64_t;
using u64 = uint64_t;
using i128 = __int128;
using u128 = unsigned __int128;
using namespace std;

void primeFact(i32 num) noexcept {
  for (i32 i{2}; i <= num / i; ++i) {
    if (num % i == 0) {
      i32 count{};
      while (num % i == 0) {
        ++count;
        num /= i;
      }
      println("{0}^{1}", i, count);
    }
  }
  if (num > 1)
    println("{0}^1", num);
  return;
}

void isPrime(i32 num) noexcept {
  for (i32 i{2}; i <= num / i; ++i) {
    if (num % i == 0) {
      println("{} IS NOT A PRIME", num);
      return;
    }
    println("{} IS A PRIME", num);
    return;
  }
  return;
}

void solve() noexcept {
  i32 num{};
  cin >> num;
  isPrime(num);
  primeFact(num);
  println("********************************************************************"
          "******************");
}

signed main(void) {
  std::ios::sync_with_stdio(false);
  cin.tie(nullptr);
  cout.tie(nullptr);

  i32 t{};
  cin >> t;
  while (t--)
    solve();
  return EXIT_SUCCESS;
}
