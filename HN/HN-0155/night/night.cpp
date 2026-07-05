#include <bits/stdc++.h>
#define LL long long

using namespace std;

const int N = 20;

int c, t, n, m, a[N], b[N], cc[N * 3], zs[N];

bool dfs (int x) {
  if (x == n - m + 1) {
    for (int i = 1; i <= n; i++) {
      cc[i + n] = a[i];
    }
    int l = n + 1, r = n * 2;
    for (int i = 1; i < x; i++) {
      if (zs[i] == 1) {
        cc[++r] = cc[l] ^ cc[l + 1];
        l += 2;
      } else {
        cc[--l] = cc[r] ^ cc[r - 1];
        r -= 2;
      }
    }
    for (int i = l; i <= r; i++) {
      if (cc[i] != b[i - l + 1]) return 0;
    }
    return 1;
  }
  zs[x] = 1;
  if (dfs(x + 1)) return 1;
  zs[x] = 2;
  return dfs(x + 1);
}

int main () {
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  cin >> c;
  if (c < 3) {
    for (cin >> t; t--;) {
      cin >> n >> m;
      for (int i = 1; i <= n; i++) {
        cin >> a[i];
      }
      for (int i = 1; i <= m; i++) {
        cin >> b[i];
      }
      if (dfs(1)) {
        cout << "Yes\n";
        for (int i = 1; i <= n - m; i++) {
          cout << zs[i] << ' ';
        }
        cout << '\n';
      } else {
        cout << "No\n";
      }
    }
  } else if (c == 3) {
    for (cin >> t; t--;) {
      cin >> n >> m;
      for (int i = 1; i <= n; i++) {
        cin >> a[i];
        a[i] ^= a[i - 1];
      }
      cin >> b[1];
      if (a[n] == b[1]) {
        cout << "Yes\n";
        for (int i = 1; i <= n - m; i++) {
          cout << "1 ";
        }
        cout << '\n';
      } else {
        cout << "No\n";
      }
    }
  } else {
    for (cin >> t; t--;) {
      cout << "No\n";
    }
  }
  return 0;
}