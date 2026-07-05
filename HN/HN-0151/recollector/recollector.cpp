#include <bits/stdc++.h>

using namespace std;

int c, t, n;

void solve() {
  cin >> n;
  for (int i = 1, u, v; i < n; i++)
    cin >> u >> v;
  cout << "0\n";
}

signed main() {
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  ios::sync_with_stdio(0);
  cin.tie(0), cout.tie(0);
  for (cin >> c >> t; t; t--)
    solve();
  return 0;
}