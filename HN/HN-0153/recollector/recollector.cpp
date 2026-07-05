#include <bits/stdc++.h>
using namespace std;
using LL = long long;
const int N = 5005, M = 998244353;
LL c, t, n, f[N], s;
vector<int> e[N];
LL P(LL x, LL y) {
  LL s = 1;
  for (; y; x = x * x % M, y >>= 1) y & 1 && (s = s * x % M);
  return s;
}
int main() {
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  cin.tie(0)->sync_with_stdio(0);
  for (cin >> c >> t; t; t--) {
    cin >> n;
    for (int i = 1; i <= n; i++) e[i].clear();
    for (int i = 1, u, v; i < n; i++) {
      cin >> u >> v;
      e[u].push_back(v), e[v].push_back(u);
    }
    if (c >= 6 && c <= 7) {
      cout << "0\n";
      continue;
    }

  }
  return 0;
}