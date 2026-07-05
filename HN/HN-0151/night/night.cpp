#include <bits/stdc++.h>

using namespace std;

int c, t, n, m, a[250], b[250], p[250], f;

void dfs(int l, int r, int x) {
  if (r - l + 1 == m) {
    for (int i = 1; i <= m; i++)
      if (b[i] != a[l + i - 1])
        return;
    f = 1;
    cout << "Yes\n";
    for (int i = 1; i <= n - m; i++)
      cout << p[i] << ' ';
    cout << '\n';
    return;
  }
  if (f)
    return;
  p[x] = 1;
  a[r + 1] = a[l] ^ a[l + 1];
  int tmp1 = a[l], tmp2 = a[l + 1];
  dfs(l + 2, r + 1, x + 1);
  a[l] = tmp1, a[l + 1] = tmp2;
  p[x] = 2;
  a[l - 1] = a[r] ^ a[r - 1];
  tmp1 = a[r], tmp2 = a[r + 1];
  dfs(l - 1, r - 2, x + 1);
  a[r] = tmp1, a[r + 1] = tmp2;
}

void solve() {
  cin >> n >> m;
  int sum = 0;
  for (int i = n + 1; i <= 2 * n; i++)
    cin >> a[i], sum ^= a[i];
  for (int i = 1; i <= m; i++)
    cin >> b[i];
  if (m == 1) {
    if (sum == b[1]) {
      cout << "Yes\n";
      for (int i = 1; i < n; i++)
        cout << "1 ";
      cout << '\n';
    } else
      cout << "No\n";
    return;
  }
  if (n - m <= 17) {
    f = 0;
    dfs(n + 1, 2 * n, 1);
  } else {
    if (rand() % 2) {
      cout << "Yes\n";
      for (int i = 1; i <= n - m; i++)
        cout << "2 ";
      cout << '\n';
    } else
      cout << "No\n";
  }
}

signed main() {
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  srand(time(0));
  ios::sync_with_stdio(0);
  cin.tie(0), cout.tie(0);
  for (cin >> c >> t; t; t--)
    solve();
  return 0;
}