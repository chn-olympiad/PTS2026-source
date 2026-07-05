#include <bits/stdc++.h>

using namespace std;

namespace Farewell {

using ll = long long;

constexpr int N = 5e3 + 5, Mod = 998244353;

inline void add(ll& x, ll y) { (x += y) >= Mod && (x -= Mod); }

ll inv[N];

void init(int n) {
  inv[1] = 1;
  for (int i = 2; i <= n; ++i) inv[i] = (Mod - Mod / i) * inv[Mod % i] % Mod;
}

int c, T, n, siz[N], h[N], sh[N];
ll dp[N][N], pre[N][N], suf[N][N], ans, tmp[N];
vector<int> g[N];

void dfs(int u, int f = 0) {
  siz[u] = 1;
  h[u] = 0;
  std::sort(g[u].begin(), g[u].end(), [&](int l, int r) { return siz[l] < siz[r]; });
  for (auto&& v : g[u]) {
    if (v == f) continue;
    dfs(v, u);
    siz[u] += siz[v];
    h[u] = max(h[u], h[v]);
  }
  ++h[u];
  std::fill(dp[u], dp[u] + h[u] + 1, 0);
  pre[0][0] = 1;
  sh[0] = 0;
  int ccnt = 0;
  for (auto&& v : g[u]) {
    if (v == f) continue;
    ++ccnt;
    sh[ccnt] = sh[ccnt - 1] + h[v];
    std::fill(pre[ccnt], pre[ccnt] + sh[ccnt] + 1, 0);
    for (int l = 1; l <= h[v]; ++l) {
      if (!dp[v][l]) continue;
      for (int sl = 0; sl <= sh[ccnt - 1]; ++sl)
        add(pre[ccnt][sl + l], pre[ccnt - 1][sl] * dp[v][l] % Mod);
    }
  }
  auto ord = ccnt + 1;
  suf[ccnt + 1][0] = 1;
  for (int c = (int)g[u].size(); c--; ) {
    auto v = g[u][c];
    if (v == f) continue;
    --ord;
    std::fill(suf[ord], suf[ord] + sh[ccnt] - sh[ord - 1] + 1, 0);
    for (int l = 1; l <= h[v]; ++l) {
      if (!dp[v][l]) continue;
      for (int sl = 0; sl <= sh[ccnt] - sh[ord]; ++sl)
        add(suf[ord][sl + l], suf[ord + 1][sl] * dp[v][l] % Mod);
    }
  }
  ord = 0;
  for (auto&& v : g[u]) {
    if (v == f) continue;
    ++ord;
    ll sp = 0;
    std::fill(tmp, tmp + sh[ccnt] - h[v] + 1, 0);
    for (int l = 0; l <= sh[ord - 1]; ++l)
      for (int r = 0; r <= sh[ccnt] - sh[ord]; ++r)
        add(tmp[l + r], pre[ord - 1][l] * suf[ord + 1][r] % Mod);
    for (int l = 1; l <= h[v]; ++l) {
      if (!dp[v][l]) continue;
      for (int sl = 0; sl <= sh[ccnt] - h[v]; ++sl) {
        ll p = l * dp[v][l] % Mod * tmp[sl] % Mod * inv[l + sl] % Mod;
        add(sp, p);
        add(dp[u][l + 1], p);
      }
    }
    add(ans, (Mod + 1 - sp) * siz[v] % Mod);
  }
  if (h[u] == 1) dp[u][1] = 1;
}

int my_main() {
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);

  cin.tie(nullptr);
  cin.sync_with_stdio(false);
  cin >> c >> T;
  init(5e3);
  while (T--) {
    cin >> n;
    for (int i = 1; i <= n; ++i) g[i].clear();
    for (int i = 1, u, v; i < n; ++i) {
      cin >> u >> v;
      g[u].push_back(v);
      g[v].push_back(u);
    }
    ans = 0;
    dfs(1);
    cout << ans << '\n';
  }

  return 0;
}

}  // namespace Farewell.

int main() { return Farewell::my_main(); }
