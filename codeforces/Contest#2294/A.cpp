#include <bits/stdc++.h>

using namespace std;

void solve() {
  int n;
  string s;
  if (!(cin >> n >> s) || s.empty()) {
    cout << 0 << '\n';
    return;
  }

  int ans = 1;
  while (ans < (int)s.size() && s[ans] == s[0]) {
    ++ans;
  }

  cout << ans << '\n';
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  if (cin >> t) {
    while (t--) {
      solve();
    }
  }

  return 0;
}
