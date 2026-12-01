#include <cmath>
#include <chrono>
#include <cstdlib>
#include <fmt/base.h>
#include "binary_exponentiation.cpp"
using namespace fmt;
class Mod {
private:
  int a, b, m;

public:
  explicit Mod(int _a, int _b, int _m) : a(_a), b(_b), m(_m) {}
  int mod_add() { return (a % m + b % m) % m; }
  int mod_sub() { return ((a % m - b % m) + m) % m; }
  int mod_mul() { return (a % m * b % m) % m; }
  int mod_exp() { return (int)std::pow(a % m, b) % m; }
  int mod_add(int a, int b, int m) { return (a % m + b % m) % m; }
  int mod_sub(int a, int b, int m) { return ((a % m - b % m) + m) % m; }
  int mod_mul(int a, int b, int m) { return (a % m * b % m) % m; }
  int mod_exp(int a, int b, int m) { return (int)std::pow(a % m, b) % m; }
  int mod_pow() { return mod_exp(); }
  void all(void) {
    println("add : {0}", mod_add());
    println("sub : {0}", mod_sub());
    println("mul : {0}", mod_mul());
    println("exp : {0}", mod_exp());
    println("pow : {0}", mod_pow());
    return;
  }
};
int main() {
  Mod mod(5, -7, 10);
  mod.all();
  return EXIT_SUCCESS;
}
