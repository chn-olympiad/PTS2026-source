#include <bits/stdc++.h>
using namespace std;
#define int long long
const int mod = 998244353;

int qpow(int a, int b) {
  int ret = 1;
  while (b) {
    if (b & 1) ret = ret * a % mod;
    a = a * a % mod, b >>= 1;
  }
  return ret;
}

const int N = 1e6 + 5;
int inv[N];
void init() {
  for (int i = 1; i <= 1e6; i++)
    inv[i] = qpow(i, mod - 2);
}

void solve() {
  int n; cin >> n;
  vector<vector<int>> g(n + 1);
  for (int i = 1; i < n; i++) {
    int u, v; cin >> u >> v;
    g[u].push_back(v), g[v].push_back(u);
  }

  int ans = 0;
  vector<vector<int>> dp(n + 1);
  vector<int> siz(n + 1, 1), dep(n + 1);
  function<void(int, int)> dfs = [&](int u, int fa) {
    for (int i = 0; i < g[u].size(); i++)
      if (g[u][i] == fa) {
        g[u].erase(g[u].begin() + i);
        break;
      }
    if (g[u].empty()) {
      dep[u] = 1;
      dp[u].resize(2, 0);
      dp[u][1] = 1;
      return ;
    }
    int mxl = 0;
    for (int v : g[u]) {
      dfs(v, u), siz[u] += siz[v], mxl += dep[v];
      dep[u] = max(dep[u], dep[v] + 1);
    }
    int m = g[u].size() - 1;
    dp[u].resize(dep[u] + 1);
    if (m == 0) {
      int son = g[u][0];
      for (int i = 1; i <= dep[u]; i++)
        dp[u][i] = dp[son][i - 1];
      return;
    }
    vector<vector<int>> pre(m + 1), suf(m + 1);
    for (int i = 0, cur = 0; i <= m; i++) {
      int v = g[u][i];
      pre[i].resize(cur + dep[v] + 1);
      if (!i) {
        for (int j = 1; j <= dep[v]; j++) pre[i][j] = dp[v][j];
        cur = dep[v];
        continue;
      } 
      for (int x = 1; x <= cur; x++) {
        for (int y = 1; y <= dep[v]; y++) {
          (pre[i][x + y] += pre[i - 1][x] * dp[v][y]) %= mod;
        }
      }
      cur += dep[v];
    }

    for (int i = m, cur = 0; ~i; i--) {
      int v = g[u][i];
      suf[i].resize(cur + dep[v] + 1);
      if (i == m) {
        for (int j = 1; j <= dep[v]; j++) suf[i][j] = dp[v][j];
        cur = dep[v];
        continue;
      } 
      for (int x = 1; x <= cur; x++) {
        for (int y = 1; y <= dep[v]; y++) {
          (suf[i][x + y] += suf[i + 1][x] * dp[v][y]) %= mod;
        }
      }
      cur += dep[v];
    }
    for (int i = 0; i <= m; i++) {
      int v = g[u][i], len;
      vector<int> cur;
      if (!i) cur = suf[i + 1], len = suf[i + 1].size() - 1;
      else if (i == m) cur = pre[i - 1], len = pre[i - 1].size() - 1;
      else {
        int ls = pre[i - 1].size() - 1, rs = suf[i + 1].size() - 1;
        len = ls + rs;
        cur.resize(len + 1);
        for (int x = 1; x <= ls; x++) for (int y = 1; y <= rs; y++)
          (cur[x + y] += pre[i - 1][x] * suf[i + 1][y]) %= mod;
      }
      for (int j = 1; j <= dep[v]; j++)
        for (int x = 1; x <= len; x++) {
          int q = dp[v][j] * cur[x] % mod;
          int p = inv[x + j] * j % mod;
          int w = p * q % mod;
          (ans += (siz[u] - siz[v] - 1) * w) %= mod;
          (dp[u][j + 1] += w) %= mod;
        }
    }

  }; dfs(1, 0);
  cout << ans << endl;
}

signed main() {
  ios::sync_with_stdio(0), cin.tie(0);
  freopen("recollector.in", "r", stdin), 
  freopen("recollector.out", "w", stdout);
  int c, T; cin >> c >> T, init(); while(T--) solve();
  return 0;
}