#include <bits/stdc++.h>
using namespace std;
#define int long long
constexpr int N = 259;
int n, m, a[N], b[N], dq[3 * N];
signed main() {
  cin.tie(nullptr)->sync_with_stdio(false);
#ifndef LOCAL
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
#endif
  int cc, tt;
  cin >> cc >> tt;
  while (tt--) {
    cin >> n >> m;
    int xr = 0;
    for (int i = 1; i <= n; ++i) cin >> a[i], xr ^= a[i];
    for (int i = 1; i <= m; ++i) cin >> b[i], xr ^= b[i];
    if (xr != 0) {
      cout << "No\n";
      continue;
    }
    if (m == 1) {
      cout << "Yes\n";
      for (int i = 1; i < n; ++i) cout << 1 << ' ';
      cout << '\n';
      continue;
    }
    else if (n - m <= 16) {
      int found = false;
      for (int i = 0; i < 1 << (n - m); ++i) {
        int hd = N + 1, tl = N;
        for (int j = 1; j <= n; ++j) dq[++tl] = a[j];
        for (int j = 0; j < n - m; ++j) {
          if (i >> j & 1) dq[--hd] = dq[tl] ^ dq[tl - 1], tl -= 2;
          else dq[++tl] = dq[hd] ^ dq[hd + 1], hd += 2;
        }
        bool ok = true;
        for (int j = hd; ok && j <= tl; ++j) ok &= dq[j] == b[j - hd + 1];
        if (ok) {
          cout << "Yes\n";
          for (int j = 0; j < n - m; ++j) cout << (i >> j & 1) + 1 << ' ';
          cout << '\n';
          found = true;
          break;
        }
      }
      if (!found) cout << "No\n";
    }
    else if (m == 2) {
      bool found = false;
      for (int i = 1; i <= n; ++i) {
        int t = 0;
        for (int j = i; j <= n; ++j) {
          t ^= a[j];
          if (t == b[1] || t == b[2]) {
            cout << "Yes\n";
            found = true;
            break;
          }
        }
      }
      if (!found) cout << "No\n";
    }
  }
}