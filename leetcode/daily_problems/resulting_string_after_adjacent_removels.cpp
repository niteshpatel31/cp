#include <bits/stdc++.h>
#include <print>

using namespace std;

class Solution {
public:
  string resultingString(string s) {
    std::string ans{};
    ans.reserve(s.size());
    for (const char ch : s) {
      if (ans.empty()) {
        ans.push_back(ch);
        continue;
      }
      int8_t diff = (ch - 96) % 26 - (ans[ans.size() - 1] - 96) % 26;
      if (diff == 1 || diff == -1 || diff == 25 || diff == -25)
        ans.pop_back();
      else
        ans.push_back(ch);
    }
    return ans;
  }
};

int main() {
  Solution sol;
  println("{}", sol.resultingString("zadb"));
  println("{}", sol.resultingString("abc"));
  println("{}", sol.resultingString("adcb"));
  println("{}", sol.resultingString("shtrspzyp"));
  println("{}", sol.resultingString("yyzvyvyvyxz"));
  return EXIT_SUCCESS;
}
