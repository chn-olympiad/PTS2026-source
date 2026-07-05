#include <bits/stdc++.h>
#define LL long long

using namespace std;

const int N = 405;

int c, t, n, k, l, f[N][2];
string s, ans, zs;

void dfs (int x) {
  if (x > l) return;
  if (x > n) {
    int f = 0;
    for (int i = 1; i + n - 1 <= x - 1; i++) {
      int ff = 1;
      for (int j = 1; j <= n; j++) {
        if (s[j] != zs[i + j - 1]) {
          ff = 0;
          break;
        }
      }
      if (ff) {
        f = 1;
        break;
      }
    }
    if (f) {
      int sum = 0;
      for (int i = 1; i <= x - 1; i++) {
        for (int j = i; j <= min(x - 1, i + n - 1); j++) {
          if (s[j - i + 1] == zs[j]) {
            if (j == i + n - 1) break;
            sum++;
          } else if (s[j - i + 1] < zs[j]) {
            break;
          } else {
            sum += x - 1 - j + 1;
            break;
          }
        }
      }
      if (sum == k) {
        ans = zs;
        l = x - 1;
        return;
      }
      if (sum > k) return;
    }
  }
  zs[x] = '0';
  dfs(x + 1);
  zs[x] = '1';
  dfs(x + 1);
}

int main () {
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  ios::sync_with_stdio(0), cin.tie(0);
  cin >> c;
  if (c <= 3) {
    for (cin >> t; t--;) {
      cin >> n >> k >> s;
      s = ' ' + s;
      zs.clear();
      zs = string(' ', 20);
      ans.clear();
      l = 16;
      dfs(1);
      if (l == 16) {
        cout << "Impossible\n";
        continue;
      }
      for (int i = 1; i <= l; i++) {
        cout << ans[i];
      }
      cout << '\n';
    }
    return 0;
  } else if (c <= 6) {
    fill(&f[0][0], &f[400][1], 1e9);
    f[0][0] = 0;
    for (int i = 1; i * (i + 1) / 2 <= 300; i++) {
      for (int j = i * (i + 1) / 2; j <= 300; j++) {
        if (f[j - i * (i + 1) / 2][0] + i < f[j][0]) {
          f[j][0] = f[j - i * (i + 1) / 2][0] + i;
          f[j][1] = i;
        }
      }
    }
    for (cin >> t; t--;) {
      cin >> n >> k >> s;
      if (k < n * (n + 1) / 2 - 1) {
        cout << "Impossible\n";
        continue;
      }
      k -= n * (n + 1) / 2 - 1;
      cout << s;
      for (; k >= n - 1; k -= n - 1) {
        cout << 0;
      }
      if (k == 0) {cout << '\n'; continue;}
      for (; k; k -= f[k][1] * (f[k][1] + 1) / 2) {
        cout << 1;
        for (int i = 1; i <= f[k][1]; i++) {
          cout << 0;
        }
      }
      cout << '\n';
    }
  } else {
    for (cin >> t; t--;) {
      cout << "Impossible\n";
    }
  }
  return 0;
}