#include <bits/stdc++.h>
#define F(i, a, b) for (int i = (a); i <= (b); ++i)
#define dF(i, a, b) for (int i = (a); i >= (b); --i)
using namespace std;
using i64 = long long;
using uint = unsigned int;
using u64 = unsigned long long;
using vec = vector<int>;

int cid;

namespace C1 {
  const int N = 1e5 + 5;
  int n, deg[N], rt, m;
  void mian() {
    cin >> n;
    F(i, 1, n - 1) {
      int u, v; cin >> u >> v;
      ++deg[u], ++deg[v];
    }
    F(u, 1, n) if (deg[u] == n - 1) rt = u;
    auto sol = [&](int u, int v) -> int {
      if (u == v) return 1;
      if (u == rt || v == rt) return 2;
      return 3;
    } ;
    cin >> m;
    while (m--) {
      int s, t, x, y, r, ans = 0; vec a, b;
      cin >> s >> t >> x >> y >> r;
      if (!x || s == t) a = {s};
      else if (s == rt || t == rt) a = {s, t};
      else a = {s, rt, t};
      if (!y || s == t) b = {t};
      else if (s == rt || t == rt) b = {s, t};
      else b = {s, rt, t};
      for (int u : a) for (int v : b) ans += (sol(u, v) <= r);
      cout << ans << "\n";
    }
  }
}

namespace C2 {
  const int N = 1e5 + 5;
  int n, m, cnt, dfn[N], st[20][N], dep[N]; vec e[N];
  void Dfs(int u, int fa) {
    st[0][dfn[u] = ++cnt] = fa, dep[u] = dep[fa] + 1;
    for (int v : e[u]) if (v != fa) Dfs(v, u);
  }
  int get(int x, int y) { return dep[x] < dep[y] ? x : y; }
  int lca(int u, int v) {
    if (u == v) return u;
    if ((u = dfn[u]) > (v = dfn[v])) swap(u, v);
    int k = __lg(v - u);
    return get(st[k][u + 1], st[k][v - (1 << k) + 1]);
  }
  int dis(int u, int v) { return dep[u] + dep[v] - 2 * dep[lca(u, v)]; }
  void mian() {
    cin >> n;
    F(i, 1, n - 1) {
      int u, v; cin >> u >> v;
      e[u].push_back(v), e[v].push_back(u);
    }
    Dfs(1, 0);
    F(i, 1, 19) F(j, 1, n - (1 << i) + 1)
      st[i][j] = get(st[i - 1][j], st[i - 1][j + (1 << i - 1)]);
    cin >> m;
    while (m--) {
      int s, t, x, y, r; cin >> s >> t >> x >> y >> r;
      if (!x && !y) cout << (s == t) << "\n";
      else if (!x || !y) cout << "1\n";
      else cout << dis(s, t) + 1 << "\n";
    }
  }
}

namespace C5 {
  const int N = 15;
  int n, m, fa[N], f[N][N], g[N][N]; vec e[N], t[N];
  void Dfs(int u, int ff)
    { fa[u] = ff; for (int v : e[u]) if (v != ff) Dfs(v, u); }
  bool cmp(int u, int v) {
    if (g[u][v] >= 0) return g[u][v];
    sort(t[u].begin(), t[u].end(), cmp);
    sort(t[v].begin(), t[v].end(), cmp);
    F(i, 1, min(t[u].size(), t[v].size())) {
      int x = t[u][i - 1], y = t[v][i - 1];
      if (cmp(x, y) > 0) return g[v][u] = 0, g[u][v] = 1;
      if (cmp(y, x) > 0) return g[v][u] = 1, g[u][v] = 0;
    }
    if (t[u].size() > t[v].size()) return g[v][u] = 0, g[u][v] = 1;
    if (t[u].size() < t[v].size()) return g[u][v] = 0, g[v][u] = 1;
    return g[u][v] = g[v][u] = 0;
  }
  void mian() {
    cin >> n;
    F(i, 1, n - 1) {
      int u, v; cin >> u >> v;
      e[u].push_back(v), e[v].push_back(u);
    }
    F(rt, 1, n) {
      F(u, 1, n) t[u].clear(); Dfs(rt, 0);
      F(u, 1, n) { int v = fa[u]; while (v) t[v].push_back(u), v = fa[v]; }
      F(u, 1, n) F(v, 1, n) g[u][v] = (u == v ? 0 : -1);
      F(u, 1, n) F(v, 1, n) f[rt][u] += cmp(v, u);
    }
    cin >> m;
    while (m--) {
      int s, t, x, y, r;
      cin >> s >> t >> x >> y >> r;
      cout << (f[s][t] + 1 <= r) << "\n";
    }
  }
}

int main() {
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
  ios::sync_with_stdio(0);
  cin.tie(0), cout.tie(0);
  cin >> cid;
  if (cid == 1) C1::mian();
  if (cid == 2) C2::mian();
  if (5 <= cid && cid <= 6) C5::mian();

  return 0;
}