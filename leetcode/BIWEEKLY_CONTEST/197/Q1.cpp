#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int candyDistribution(int a, int c) {
    c++;
    int bob = c / 8;
    bob += (c % 8) ? 1 : 0;
    c = a;
    a /= 4;
    a -= (c % 4) ? 1 : 0;
    if (bob - a >= 2) {
      bob -= (bob - a) / 2;
    }

    return --bob * 5;
  }
};

int main() {
  Solution sl;
  println("minute -> {}", sl.candyDistribution(9, 15));
  println("minute -> {}", sl.candyDistribution(6, 16));
  println("minute -> {}", sl.candyDistribution(7, 3));
  println("minute -> {}", sl.candyDistribution(3, 9));
  return EXIT_SUCCESS;
}
