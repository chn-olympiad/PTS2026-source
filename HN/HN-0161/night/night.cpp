// BLuemoon_
#include <bits/stdc++.h>

using namespace std;
using LL = long long;

const int kMaxN = 2e5 + 5;

LL cT, T = 1, n, m, a[kMaxN], b[kMaxN], ans;
deque<int> f, g;

int main() {
  ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
  freopen("night.in", "r", stdin), freopen("night.out", "w", stdout);
  for (cin >> cT >> T; T; T--, ans = 0) {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
      cin >> a[i];
    }
    for (int i = 1; i <= m; i++) {
      cin >> b[i];
    }
    if (cT == 3) {
      for (int i = 1; i <= n; i++) {
        ans ^= a[i];
      }
      if (ans == b[1]) {
        cout << "Yes\n";
        for (int i = 1; i < n; i++) {
          cout << "1 ";
        }
        cout << '\n';
      } else {
        cout << "No\n";
      }
      continue;
    }
    if (1 <= cT && cT <= 2) {
      g.clear();
      for (int i = 1; i <= m; i++) {
        g.push_back(b[i]);
      }
      for (int i = 0; i < 1 << (n - m); i++) {
        f.clear();
        for (int i = 1; i <= n; i++) {
          f.push_back(a[i]);
        }
        for (int j = 0; j < n - m; j++) {
          if (i >> j & 1) {
            int x = f.back(), y;
            f.pop_back(), y = f.back(), f.pop_back(), f.push_front(x ^ y);
          } else {
            int x = f.front(), y;
            f.pop_front(), y = f.front(), f.pop_front(), f.push_back(x ^ y);
          }
        }
        if (f == g) {
          cout << "Yes\n";
          for (int j = 0; j < n - m; j++) {
            cout << (i >> j & 1) + 1 << ' ';
          }
          cout << '\n', ans = 1;
          break;
        }
      }
      if (!ans) {
        cout << "No\n";
      }
      continue;
    }
    cout << "No\n";
  }
  return 0;
}
// g++ night.cpp -std=c++14 -O2 -o night && ./night