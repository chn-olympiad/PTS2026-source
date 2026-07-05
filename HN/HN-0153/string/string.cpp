#include <bits/stdc++.h>
using namespace std;
using LL = long long;
int c, t, n, k;
string s;
string C() {
  for (int l = n; l <= 15; l++) {
    for (int i = 0; i < (1 << l); i++) {
      string t = "";
      for (int j = 0; j < l; j++) t += ((i >> j) & 1) + '0';
      bool f = 0;
      for (int j = 0; j + n - 1 < l; j++) f |= t.substr(j, n) == s;
      if (!f) continue;
      int c = 0;
      for (int j = 0; j < l; j++) {
        for (int m = 1; j + m - 1 < l; m++) c += t.substr(j, m) < s;
      }
      if (c == k) return t;
    }
  }
  return "Impossible";
}
int main() {
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  cin.tie(0)->sync_with_stdio(0);
  for (cin >> c >> t; t; t--) {
    cin >> n >> k >> s;
    if (c >= 1 && c <= 3) {
      cout << C() << "\n";
    }
  }
  return 0;
}
/*
000000
*/