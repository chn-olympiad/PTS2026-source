// BLuemoon_
#include <bits/stdc++.h>

using namespace std;
using LL = long long;

const int kMaxN = 205;

LL cT, T = 1, n, k, a[kMaxN], ans;
string s, t;

int main() {
  ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
  freopen("string.in", "r", stdin), freopen("string.out", "w", stdout);
  for (cin >> cT >> T; T; T--, ans = 0) {
    cin >> n >> k >> s;
    if (1 <= cT && cT <= 3) {
      for (int m = 1; m <= 15; m++) {
        for (int i = 0, j; i < 1 << m; i++) {
          t = " ", j = i;
          for (int l = 1; l <= m; l++) {
            t += (char)('0' + (j & 1)), j >>= 1;
          }
          bool G = 0;
          for (int sz = 1; sz <= m - n + 1; sz++) {
            bool F = 1;
            for (int j = sz, l = 0; l < n; j++, l++) {
              F &= (t[j] == s[l]);
            }
            G |= F;
          }
          if (!G) {
            continue;
          }
          int tot = 0;
          for (int l = 1; l <= m; l++) {
            for (int r = l; r <= m; r++) {
              tot += t.substr(l, r - l + 1) < s;
            }
          }
          if (tot == k) {
            cout << t.substr(1) << '\n', ans = 1;
            break;
          }
        }
        if (ans) {
          break;
        }
      }
      if (!ans) {
        cout << "Impossible\n";
      }
      continue;
    }
    cout << "Impossible\n";
  }
  return 0;
}
// g++ string.cpp -std=c++14 -O2 -o string && ./string