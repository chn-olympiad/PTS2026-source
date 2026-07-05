#include <bits/stdc++.h>
using namespace std;
constexpr int N = 5009, md = 998244353;
int n, sz[N], f[N][N], g[N], inv[N], mxd[N], dep[N], son[N], ans;
vector<int> es[N];
void dfs(int x, int ff) {
  son[x] = 0, sz[x] = mxd[x] = 1, dep[x] = 0;
  for (int y : es[x]) {
    if (y ^ ff) {
      dfs(y, x);
      if (dep[y] > dep[son[x]]) son[x] = y;
      sz[x] += sz[y], mxd[x] += dep[y];
    }
  }
  dep[x] = dep[son[x]] + 1;
  for (int i = 0; i <= dep[x]; ++i) f[x][i] = 0;
  if (dep[x] == 1) f[x][1] = 1;
  for (int ban : es[x]) {
    if (ban ^ ff) {
      for (int i = 0; i <= mxd[x]; ++i) g[i] = 0;
      g[0] = 1;
      int siz = 1;
      for (int y : es[x]) {
        if (ban ^ y && y ^ ff) {
          for (int i = siz; i >= 0; --i) {
            int val = g[i]; g[i] = 0;
            for (int j = 0; j <= dep[y]; ++j) g[j + i] = (g[j + i] + 1LL * val * f[y][j]) % md;
          }
          siz += dep[y];
        }
      }
      for (int i = 0; i <= dep[ban]; ++i) {
        for (int k = 0; k <= mxd[x] - dep[ban]; ++k) {
          ans = (ans + 1LL * f[ban][i] * i % md * inv[i + k] % md * g[k] % md * sz[ban] % md) % md;
          f[x][i + 1] = (f[x][i + 1] + 1LL * f[ban][i] * i % md * inv[i + k] % md * g[k] % md) % md;
        }
      }
    }
  }
}
signed main() {
  cin.tie(nullptr)->sync_with_stdio(false);
#ifndef LOCAL
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
#endif
  int cc, tt;
  cin >> cc >> tt;
  inv[0] = inv[1] = 1;
  for (int i = 2; i < N; ++i) inv[i] = (md - 1LL * md / i * inv[md % i] % md) % md;
  while (tt--) {
    cin >> n;
    for (int i = 1; i <= n; ++i) es[i].clear();
    for (int i = 1, x, y; i < n; ++i) {
      cin >> x >> y;
      es[x].push_back(y), es[y].push_back(x);
    }
    ans = 0;
    dfs(1, 0);
    int all = 0;
    for (int i = 2; i <= n; ++i) all = (all + sz[i]) % md;
    ans = (all - ans + md) % md;
    cout << ans << '\n';
  }
}