#include <bits/stdc++.h>
using namespace std;

ifstream inf("recollector.in");
ofstream ouf("recollector.out");

using i64 = long long;
const i64 mod = 998244353;

namespace math {
  i64 qpow(i64 a, i64 n) {
    i64 res = 1;
    while (n) {
      if (n & 1) res = res * a % mod;
      a = a * a % mod, n >>= 1;
    }
    return res;
  }
  i64 inv(i64 a) { return qpow(a, mod - 2); }
}

class poly : public vector<i64> {
public :
  using vector::vector;
  int fr;
};
poly operator*(const poly &a, const poly &b) {
  poly res;
  res.fr = a.fr + b.fr;
  res.resize(0);
  int n = a.size(), m = b.size();
  if (!n || !m) return res;
  res.resize(n + m - 1);
  for (int i = 0; i < n; ++i) for (int j = 0; j < m; ++j)
    res[i + j] = (res[i + j] + a[i] * b[j]) % mod;
  return res;
}
poly div(const poly &a, const poly &b) {
  poly res;
  res.fr = a.fr - b.fr;
  int n = a.size(), m = b.size();
  res.resize(n - m + 1);
  auto iw = math::inv(b[0]);
  for (int i = 0; i < n - m + 1; ++i) {
    i64 s = a[i];
    for (int j = max(0, i - m + 1); j < i; ++j) if (i - j < m)
      s = (s + mod - res[j] * b[i - j] % mod) % mod;
    res[i] = s * iw % mod;
  }
  return res;
}
poly one() {
  poly res({1});
  res.fr = 0;
  return res;
}

const int N = 5007;

int cid, T;
int n; vector<int> adj[N];
i64 iv[N];

namespace bf {
  poly dp[N];
  i64 f[N];
  int sz[N];
  int mndep[N];

  void dfs(int u, int fs) {
    dp[u].clear();
    f[u] = 0;
    sz[u] = 1;
    vector<int> son;
    mndep[u] = INT_MAX;
    for (int v : adj[u]) if (v != fs) {
      son.emplace_back(v);
      dfs(v, u);
      sz[u] += sz[v];
      mndep[u] = min(mndep[u], mndep[v] + 1);
    }
    int w = son.size();
    if (w == 0) {
      dp[u] = poly({1});
      dp[u].fr = 1;
      mndep[u] = 1;
      return;
    }
    poly sum = one();
    for (int v : son) sum = sum * dp[v];
    for (int i = 0; i < w; ++i) {
      int v = son[i];
      auto cur = div(sum, dp[v]);
      for (int j = 0; j < dp[v].size(); ++j)
        dp[v][j] = dp[v][j] * (dp[v].fr + j) % mod;
      if (dp[u].size() <= dp[v].fr + dp[v].size())
        dp[u].resize(dp[v].fr + dp[v].size() + 1);
      for (int j = 0; j < cur.size(); ++j)
        for (int k = 0; k < dp[v].size(); ++k) {
          auto curp = cur[j] * dp[v][k] % mod * iv[cur.fr + dp[v].fr + j + k];
          f[v] = (f[v] + curp) % mod;
          dp[u][dp[v].fr + k + 1] = (dp[u][dp[v].fr + k + 1] + curp) % mod;
        }
    }
    dp[u].erase(dp[u].begin(), dp[u].begin() + mndep[u]);
    dp[u].fr = mndep[u];
  }

  void main() {
    dfs(1, 0);
    i64 ans = 0;
    for (int i = 2; i <= n; ++i)
      ans = (ans + (mod + 1 - f[i]) * sz[i]) % mod;
    // for (int i = 1; i <= n; ++i) cerr << f[i] << " \n"[i == n];
    ouf << ans << "\n";
  }
}

namespace work {
  void main() {
    inf >> cid >> T;
    for (int i = 1; i < N; ++i) iv[i] = math::inv(i);
    for (int cas = 1; cas <= T; ++cas) {
      for (int i = 1; i <= n; ++i) adj[i].clear();
      inf >> n;
      for (int i = 1; i < n; ++i) {
        int u, v; inf >> u >> v;
        adj[u].emplace_back(v);
        adj[v].emplace_back(u);
      }
      bf::main();
    }
  }
}

int main() {
  ios::sync_with_stdio(false), inf.tie(nullptr);
  work::main();
  ouf.flush();
// #ifdef check_memory
//   while (true);
// #endif
  return 0;
}