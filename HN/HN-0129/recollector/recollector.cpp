#include <bits/stdc++.h>

using namespace std;
using ll = long long;

void FileIO (string s) {
  freopen((s + ".in").c_str(), "r", stdin);
  freopen((s + ".out").c_str(), "w", stdout);
}

const int N = 5010, mod = 998244353;

int TestID, T, n, ans, dp[N][N], pre[N][N], suf[N][N], dis[N], dep[N], sum[N], p[N];
vector<int> g[N];

int qmod (int x, int y) {
  int ret = 1;
  while (y) ret = ((y & 1) ? 1ll * ret * x % mod : ret), y >>= 1, x = 1ll * x * x % mod;
  return ret;
}

void dfs (int x, int fa) {
  sum[x] = dep[x] = 1;
  if (g[x].size() == 1 && fa) {
    dp[x][1] = 1;
    return ;
  }
  for (int i : g[x])
    if (i != fa)
      dfs(i, x), sum[x] += sum[i], dep[x] = max(dep[x], dep[i] + 1);
  pre[0][0] = 1, suf[g[x].size() + 1][0] = 1;
  for (int i = 1; i <= sum[x]; i++) suf[g[x].size() + 1][i] = 0;
  for (int i = 1; i <= g[x].size(); i++) {
    int y = g[x][i - 1];
    if (y == fa) for (int j = 0; j <= sum[x]; j++) pre[i][j] = pre[i - 1][j];
    else {
      for (int j = 0; j <= sum[x]; j++) {
        pre[i][j] = 0;
        for (int k = 0; k <= dep[y] && k <= j; k++) pre[i][j] = (pre[i][j] + 1ll * pre[i - 1][j - k] * dp[y][k]) % mod;
      }
    }
  }
  // if (x == 2) cout << "!" << pre[1][0] << '\n';
  for (int i = g[x].size(); i; i--) {
    int y = g[x][i - 1];
    if (y == fa) for (int j = 0; j <= sum[x]; j++) suf[i][j] = suf[i + 1][j];
    else {
      for (int j = 0; j <= sum[x]; j++) {
        suf[i][j] = 0;
        for (int k = 0; k <= dep[y] && k <= j; k++) suf[i][j] = (suf[i][j] + 1ll * suf[i + 1][j - k] * dp[y][k]) % mod;
      }
    }
  }
  for (int i = 1; i <= g[x].size(); i++) {
    int y = g[x][i - 1];
    if (y != fa) {
      for (int j = 0; j <= sum[x]; j++) dis[j] = 0;
      for (int j = 0; j <= sum[x]; j++)
        for (int k = 0; k <= sum[x] - j; k++)
          dis[j + k] = (dis[j + k] + 1ll * pre[i - 1][j] * suf[i + 1][k]) % mod;
      for (int j = 1; j <= dep[y]; j++)
        for (int k = 0; k <= sum[x] - j; k++)
          ans = (ans + 1ll * p[j + k] * k % mod * dis[k] % mod * dp[y][j] % mod * sum[y]) % mod, dp[x][j + 1] = (dp[x][j + 1] + 1ll * p[j + k] * j % mod * dis[k] % mod * dp[y][j]) % mod;
      // if (y == 4) cout << "?" << pre[1][0] << '\n';
    }
  }
}

void Solve () {
  cin >> n, ans = 0;
  for (int i = 1; i <= n; i++) p[i] = qmod(i, mod - 2);
  for (int i = 1, x, y; i < n; i++)
    cin >> x >> y, g[x].push_back(y), g[y].push_back(x);
  // cout << g[2][0] << ' ' << g[2][1] << ' ' << g[2][2] << '\n';
  dfs(1, 0);
  /*for (int i = 1; i <= n; i++, cout << '\n')
    for (int j = 1; j <= n; j++)
      cout << dp[i][j] << ' ';*/
  cout << ans;
  for (int i = 1; i <= n; g[i] = vector<int> (), i++)
    for (int j = 1; j <= n; j++)
      dp[i][j] = 0;
}

signed main () {
  ios::sync_with_stdio(0), cin.tie(0);
  FileIO("recollector");
  for (cin >> TestID >> T; T--; Solve(), cout << '\n') {}
  return 0;
}
