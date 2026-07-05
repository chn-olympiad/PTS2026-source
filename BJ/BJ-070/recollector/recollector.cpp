#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define IL inline
const int N = 5005, mod = 998244353;
IL void uadd(int &x, int y) { if ((x += y) >= mod) x -= mod; }
IL int add(int x, int y) { return x + y < mod ? x + y : x + y - mod; }
IL int sub(int x, int y) { return x < y ? x + mod - y : x - y; } 
IL int qpow(int x, int y = mod - 2, int r = 1) { for (; y; y >>= 1, x = 1LL * x * x % mod) if (y & 1) r = 1LL * r * x % mod; return r; }
int n, sz1[N], fa[N], dep[N], len[N], lens[N], ans[N], inv[N << 1];
int p2[N][N], p3[N][N], p4[N][N], P2[N], tot, pr[N], pg[N];
vector<int> g[N], son;
void fz(int l, int r) {
  if (l == r) {
    for (int i = 0; i <= tot; ++i)
      p2[son[l]][i] = P2[i];
    return;
  }
  int mid = (l + r) >> 1, tot1 = tot;
  vector<int> Pt(tot + 1);
  for (int i = 0; i <= tot; ++i) Pt[i] = P2[i];
  for (int id = l; id <= mid; ++id) {
    int v = son[id];
    for (int i = 0; i <= tot; ++i) {
      for (int j = 0; j <= len[v]; ++j) {
        uadd(pg[i + j], 1LL * P2[i] * p3[v][j] % mod);
      }
    }
    tot += len[v];
    for (int i = 0; i <= tot; ++i) {
      P2[i] = pg[i], pg[i] = 0;
    }
  }
  fz(mid + 1, r);
  tot = tot1;
  for (int i = 0; i <= tot; ++i) P2[i] = Pt[i];
  for (int id = mid + 1; id <= r; ++id) {
    int v = son[id];
    for (int i = 0; i <= tot; ++i) {
      for (int j = 0; j <= len[v]; ++j) {
        uadd(pg[i + j], 1LL * P2[i] * p3[v][j] % mod);
      }
    }
    tot += len[v];
    for (int i = 0; i <= tot; ++i) {
      P2[i] = pg[i], pg[i] = 0;
    }
  }
  fz(l, mid);
}
void dfs(int u) {
  dep[u] = dep[fa[u]] + 1;
  len[u] = sz1[u] = 1, lens[u] = 0;
  for (int v : g[u]) {
    if (v == fa[u]) continue;
    fa[v] = u, dfs(v), sz1[u] += sz1[v];
    len[u] = max(len[u], len[v] + 1);
    lens[u] += len[v];
  }
  if (len[u] == 1)
    p3[u][1] = 1;
  son.clear();
  for (int v : g[u]) {
    if (v != fa[u]) son.push_back(v);
  }
  if (son.size())
    P2[0] = 1, fz(0, (int)son.size() - 1);
  for (int i = 0; i <= tot; ++i) P2[i] = 0;
  tot = 0;
  for (int v : g[u]) {
    if (v == fa[u]) continue;
    int sz = lens[u] - len[v];
    for (int i = 0; i <= len[v]; ++i)
      for (int j = 0; j <= sz; ++j)
        uadd(p4[v][i], 1LL * p2[v][j] * i % mod * inv[i + j] % mod);
    for (int i = 0; i <= len[v]; ++i)
      uadd(p3[u][i + 1], 1LL * p3[v][i] * p4[v][i] % mod),
      uadd(pr[v], 1LL * p3[v][i] * p4[v][i] % mod);
  }
}
void solve() {
  cin >> n;
  for (int i = 0, u, v; i < n - 1; ++i)
    cin >> u >> v, g[u].push_back(v), g[v].push_back(u);
  dfs(1);
  int res = 0;
  for (int i = 2; i <= n; ++i)
    uadd(res, 1LL * sub(1, pr[i]) * sz1[i] % mod);
  cout << res << '\n';
  for (int i = 1; i <= n; ++i) {
    for (int j = 0; j <= n; ++j) {
      p2[i][j] = p3[i][j] = p4[i][j] = 0;
    }
    g[i].clear();
    dep[i] = fa[i] = sz1[i] = ans[i] = len[i] = lens[i] = pr[i] = P2[i] = pg[i] = 0;
  }
  tot = 0;
}
signed main() {
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  ios::sync_with_stdio(0); cin.tie(0);
  inv[1] = 1;
  for (int i = 2; i < (N << 1); ++i)
    inv[i] = 1LL * inv[mod % i] * (mod - mod / i) % mod;
  int cs, _; cin >> cs >> _; while (_--) solve();
  return 0;
}