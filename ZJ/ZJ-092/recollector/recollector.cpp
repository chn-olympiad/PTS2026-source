#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;

constexpr int N = 5e3 + 5;
constexpr int P = 998244353;

ll qpow(ll x, ll y, ll k = 1) {
  for (; y; y >>= 1, x = x * x % P) {
    if (y & 1) k = k * x % P;
  }
  return k;
}

int sub_id, T;
ll inv_i[N << 1], p_heavy[N];
int n, dp[N][N], up[N], down[N], f[N][N], tmp[N][N], sz[N], sumup[N];
vector<int> G[N], H[N];

void dfs_pre(int u, int fa = -1) {
  sz[u] = 1, up[u] = 0;
  for (int v : G[u]) {
    if (v == fa) continue;
    H[u].push_back(v);
    dfs_pre(v, u);
    sz[u] += sz[v], up[u] = max(up[u], up[v]);
  }
  ++up[u];
}

vector<vector<int>> L[N];

void dfs(int u) {
  if (H[u].empty()) {
    for (int i = 0; i <= n; ++i) {
      dp[u][i] = 0;
    }
    dp[u][1] = 1;
    return;
  }

  for (int v : H[u]) {
    dfs(v);
  }

  L[u].clear();
  L[u].resize(H[u].size());

  L[u][0] = {1};

  sumup[u] = 0;

  for (int ca = 0; ca < static_cast<int>(H[u].size()) - 1; ++ca) {

    int v = H[u][ca];

    for (int i = 0; i <= sumup[u]; ++i) {
      for (int j = 0; j <= up[v]; ++j) {
        tmp[u][i + j] = (tmp[u][i + j] + 1ll * L[u][ca][i] * dp[v][j]) % P;
      }
    }

    sumup[u] += up[v];

    L[u][ca + 1].resize(sumup[u] + 1);

    for (int i = 0; i <= sumup[u]; ++i) {
      L[u][ca + 1][i] = tmp[u][i], tmp[u][i] = 0;
    }
  }

  for (int i = 0; i <= n; ++i) {
    f[u][i] = dp[u][i] = 0;
  }
  f[u][0] = 1;
  int tmp_sum_up = 0;


  for (int ca = static_cast<int>(H[u].size()) - 1; ca >= 0; --ca) {

    int v = H[u][ca];

    for (int i = 0; i < static_cast<int>(L[u][ca].size()); ++i) {
      for (int j = 0; j <= tmp_sum_up; ++j) {
        tmp[u][i + j] = (tmp[u][i + j] + 1ll * L[u][ca][i] * f[u][j]) % P;
      }
    }

    for (int i = 0; i < tmp_sum_up + static_cast<int>(L[u][ca].size()); ++i) {
      for (int j = 0; j <= up[v]; ++j) {
        ll val = 1ll * dp[v][j] * tmp[u][i] % P * j % P * inv_i[i + j];
        dp[u][j] = (dp[u][j] + val) % P;
        p_heavy[v] = (p_heavy[v] + val) % P;
      }
      tmp[u][i] = 0;
    }

    for (int i = 0; i <= tmp_sum_up; ++i) {
      for (int j = 0; j <= up[v]; ++j) {
        tmp[u][i + j] = (tmp[u][i + j] + 1ll * f[u][i] * dp[v][j]) % P;
      }
    }

    tmp_sum_up += up[v];

    for (int i = 0; i <= tmp_sum_up; ++i) {
      f[u][i] = tmp[u][i], tmp[u][i] = 0;
    }
  }

  L[u].clear();
  L[u].shrink_to_fit();

  for (int i = n; i >= 1; --i) {
    dp[u][i] = dp[u][i - 1];
  }
  dp[u][0] = 0;
}

void solve_main() {
  cin >> n;
  for (int i = 1; i <= n; ++i) {
    G[i].clear(), H[i].clear(), p_heavy[i] = 0;
  }
  inv_i[1] = 1;
  for (int i = 2; i <= n * 2; ++i) {
    inv_i[i] = 1ll * (P - P / i) * inv_i[P % i] % P;
  }
  for (int i = 1, u, v; i < n; ++i) {
    cin >> u >> v;
    G[u].push_back(v);
    G[v].push_back(u);
  }
  dfs_pre(1);
  for (int i = 1; i <= n; ++i) {
    sort(H[i].begin(), H[i].end(), [&](int x, int y) {
      return sz[x] < sz[y];
    });
  }
  dfs(1);

  ll ans = 0;
  for (int i = 2; i <= n; ++i) {
    ans = (ans + 1ll * (P + 1 - p_heavy[i]) * sz[i]) % P;
  }
  cout << ans << '\n';
}

int main() {
  assert(freopen("recollector.in", "r", stdin));
  assert(freopen("recollector.out", "w", stdout));
  cin.tie(nullptr)->sync_with_stdio(false);
  cin >> sub_id >> T;
  while (T--) {
    solve_main();
  }
  return 0;
}