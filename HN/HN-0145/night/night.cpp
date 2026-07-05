#include <bits/stdc++.h>

using namespace std;

const int N = 305;

int a[N], b[N], c[N], n, m;

void solve() {
  cin >> n >> m;
  for (int i = 1; i <= n; i++) {
    cin >> a[i];
  }
  for (int i = 1; i <= m; i++) {
    cin >> b[i];
  }
  int len = n - m, ans = 0;
  for (int s = 0; s < (1 << len); s++) {
    for (int i = n + 1; i <= 2 * n; i++) {
      c[i] = a[i - n];
    }
    int h = n + 1, t = 2 * n;
    for (int i = 0; i < len; i++) {
      if ((s >> i) & 1) {
        t++;
        c[t] = c[h] ^ c[h + 1];
        h += 2;
      } else {
        h--;
        c[h] = c[t] ^ c[t - 1];
        t -= 2;
      }
    }
    bool flag = 1;
    for (int i = h, j = 1; i <= t; j++, i++) {
      if (c[i] != b[j]) {
        flag = 0;
        break;
      }
    }
    if (flag) {
      cout << "Yes\n";
      ans = 1;
      for (int i = 0; i < len; i++) {
        if ((s >> i) & 1) {
          cout << 1 << " ";
        } else {
          cout << 2 << " ";
        }
      }
      cout << "\n";
      break;
    }
  }
  if (ans == 0) {
    cout << "No\n";
  }
}

int main() {
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  ios::sync_with_stdio(0);
  cin.tie(0), cout.tie(0);
  int c, T;
  cin >> c >> T;
  for (; T--; ){
    if (c <= 2) {
      solve();
    }
  }
  return 0;
}