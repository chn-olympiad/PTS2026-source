#include <bits/stdc++.h>
#define int long long

using namespace std;

const int N = 5005, mod = 998244353;

vector<int> g[N], son[N];
int sz[N], inv[N];
int dp[N][N];
int predp[N][N], sufdp[N][N], totdp[N];
int ans;
int n;

int qp(int x, int y = mod - 2) {
  int ans = 1;
  while (y) {
    if (y & 1) {
      (ans *= x) %= mod;
    }
    (x *= x) %= mod;
    y >>= 1;
  }
  return ans;
}

void dfs(int u, int fa) {
  sz[u] = 1;
  int sum = 0;
  for (int v : g[u]) {
    if (v != fa) {
      dfs(v, u);
      sz[u] += sz[v];
      son[u].push_back(v);
    }
  }
  if (son[u].empty()) {
    dp[u][1] = 1;
    return;
  }
  predp[0][0] = 1;
  for (int i = 1; i < son[u].size(); i++) {
    int v = son[u][i - 1];
    if (v != fa) {
      for (int j = 0; j < sz[u]; j++) {
        if (predp[i - 1][j]) {
          for (int k = 1; j + k <= sz[u] && k <= sz[v]; k++) {
            (predp[i][j + k] += predp[i - 1][j] * dp[v][k]) %= mod;
          }
        }
      }
    }
  }
  sufdp[son[u].size() - 1][0] = 1;
  for (int i = son[u].size() - 2; ~i; i--) {
    int v = son[u][i + 1];
    if (v != fa) {
      for (int j = 0; j < sz[u]; j++) {
        if (sufdp[i + 1][j]) {
          for (int k = 1; j + k <= sz[u] && k <= sz[v]; k++) {
            (sufdp[i][j + k] += sufdp[i + 1][j] * dp[v][k]) %= mod;
          }
        }
      }
    }
  }
  for (int i = 0; i < son[u].size(); i++) {
    int v = son[u][i];
    int tot = 0;
    for (int j = 0; j <= sz[u] - sz[v]; j++) {
      totdp[j] = 0;
    }
    for (int j = 0; j < sz[u] - sz[v]; j++) {
      if (!predp[i][j]) {
        continue;
      }
      for (int k = 0; j + k < sz[u] - sz[v]; k++) {
        if (!sufdp[i][k]) {
          continue;
        }
        (totdp[j + k] += predp[i][j] * sufdp[i][k]) %= mod;
      }
    }
    for (int j = 0; j < sz[u] - sz[v]; j++) {
      if (!totdp[j]) {
        continue;
      }
      for (int l = 1; l + j <= sz[u]; l++) {
        if (!dp[v][l]) {
          continue;
        }
        // cout << u << ' ' << v << ' ' << i << ' ' << j << ' ' << k << ' ' << l << ' ' << dp[v][l] << ' ' << predp[i][j] << ' ' << sufdp[i][k] << "?\n";
        (dp[u][l + 1] += dp[v][l] * totdp[j] % mod * l % mod * inv[j + l]) %= mod;
        // (ans += sz[v] % mod * dp[v][l] % mod * (mod + 1 - predp[i][j] % mod * sufdp[i][k] % mod * l % mod * qp(j + k + l) % mod)) %= mod;
        (tot += dp[v][l] % mod * (totdp[j] % mod * l % mod * inv[j + l] % mod)) %= mod;
        // cout << u << ' ' << v << ' ' << ans << "?\n";
      }
    }
    (ans += (mod + 1 - tot) * sz[v]) %= mod;
  }
  for (int i = 0; i <= son[u].size(); i++) {
    for (int j = 0; j <= sz[u]; j++) {
      predp[i][j] = sufdp[i][j] = 0;
    }
  }
  // cerr << u << " | ";
  // for (int i = 1; i <= n; i++) {
  //   cout << dp[u][i] << ' ';
  // }
  // cout << '\n';
}

random_device rd;
mt19937 eng(rd());

void solve(int t) {
  cin >> n;
  for (int i = 1; i < n; i++) {
    int u, v;
    cin >> u >> v;
    g[u].push_back(v);
    g[v].push_back(u);
  }
  for (int i = 1; i <= n; i++) {
    shuffle(g[i].begin(), g[i].end(), eng);
  }
  dfs(1, 0);
  cout << ans << '\n';
  for (int i = 1; i <= n; i++) {
    g[i].clear();
    son[i].clear();
  }
  memset(dp, 0, sizeof(dp));
  ans = 0;
}

signed main() {
  ios::sync_with_stdio(0);
  cin.tie(0), cout.tie(0);
  // freopen("recollector.in", "r", stdin);
  // freopen("recollector.out", "w", stdout);
  for (int i = 1; i < N; i++) {
    inv[i] = qp(i);
  }
  int c, t;
  cin >> c >> t;
  while (t--) {
    solve(t);
  }
}