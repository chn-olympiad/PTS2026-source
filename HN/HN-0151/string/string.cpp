#include <bits/stdc++.h>

using namespace std;

int c, t, n, k, f, cnt, p[20];
string s;

bool dfs(int x, int l) {
  if (x > l) {
    f = cnt = 0;
    for (int i = 1; i <= l; i++) {
      int f1 = 1, f2 = 0;
      for (int j = i; j <= l; j++) {
        if (p[j] > s[j - i + 1] - '0')
          f2 = (f2 > 0 ? 1 : -1), f1 = 0;
        if (p[j] < s[j - i + 1] - '0')
          f2 = (f2 < 0 ? -1 : 1), f1 = 0;
        if (j - i + 1 == n)
          f |= f1, f2 = (f2 ? f2 : -1);
        cnt += (f2 >= 0);
      }
    }
    if (f && cnt == k)
      return 1;
    return 0;
  }
  p[x] = 0;
  if (dfs(x + 1, l))
    return 1;
  p[x] = 1;
  return dfs(x + 1, l);
}

void solve() {
  cin >> n >> k >> s;
  if (c <= 3) {
    s = ' ' + s;
    for (int i = 1; i <= 15; i++)
      if (dfs(1, i)) {
        for (int j = 1; j <= i; j++)
          cout << p[j];
        cout << '\n';
        return;
      }
    cout << "Impossible\n";
    return;
  }
  if (c <= 6) {
    if (n == 1) {
      cout << (k ? "Impossible\n" : "0\n");
      return;
    }
    k -= (2 + n) * (n - 1) / 2;
    if (k < 0) {
      cout << "Impossible\n";
      return;
    }
    int mn = 1e9, id = 0;
    for (int i = 0; i <= k / (n - 1); i++) {
      int x = k - i * (n - 1), len = i;
      while (x) {
        len++;
        for (int i = 1; i <= n - 1 && i <= x; i++)
          len++, x -= i;
      }
      if (len < mn)
        mn = len, id = i;
    }
    cout << s;
    for (int i = 1; i <= id; i++)
      cout << '0';
    k -= id * (n - 1);
    while (k) {
      cout << '1';
      for (int i = 1; i <= n - 1 && i <= k; i++)
        cout << '0', k -= i;
    }
    cout << '\n';
    return;
  }
  cout << "Impossible\n";
}

signed main() {
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  ios::sync_with_stdio(0);
  cin.tie(0), cout.tie(0);
  for (cin >> c >> t; t; t--)
    solve();
  return 0;
}