#include <bits/stdc++.h>

using namespace std;

namespace Farewell {

constexpr int N = 1e5 + 5, LogN = 17 + 1;

using ll = long long;
using Vi = std::vector<int>;

int c, n, T;
Vi g[N];

namespace A {

int x;

int f(int u, int v) {
  return u == x ? v == x ? 1 : 2 : v == u ? 1 : v == x ? 2 : 3;
}

void solve() {
  x = 1;
  if (n != 2) while (g[x].size() == 1) ++x;
  for (int s, t, ox, oy, r; T--; ) {
    cin >> s >> t >> ox >> oy >> r;
    auto P = (s == t ? Vi{s} : s == x || t == x ? Vi{s, t} : Vi{s, x, t});
    auto X = (!ox ? Vi{s} : P);
    auto Y = (!oy ? Vi{t} : P);
    int ans = 0;
    for (auto&& u : X)
      for (auto&& v : Y) ans += (f(u, v) <= r);
    cout << ans << '\n';
  }
}

}

namespace B1 {

struct Fenwick {
  void init() {
    std::fill(d + 1, d + n + 1, 0);
    std::fill(di + 1, di + n + 1, 0ll);
  }

  void add(int x, int v) {
    for (int i = x; i <= n; i += (i & -i)) {
      d[i] += v;
      di[i] += (ll)x * v;
    }
  }

  void add(int l, int r, int v) {
    add(l, v);
    add(r + 1, -v);
  }

  int query(int x) const {
    ll s = 0, si = 0;
    for (int i = x; i; i &= i - 1) {
      s += d[i];
      si += di[i];
    }
    return (int)((x + 1) * s - si);
  }

  int query(int l, int r) const { return query(r) - query(l - 1); }

  int d[N];
  ll di[N];
} fwk;

int fa[N], dep[N], siz[N], hsn[N], ord, dfn[N], top[N];

// bool cmp(int u, int v) { return dep[u] < dep[v]; }

void dfs(int u, int f = 0) {
  fa[u] = f;
  dep[u] = dep[f] + 1;
  siz[u] = 1;
  for (auto&& v : g[u]) {
    if (v == f) continue;
    dfs(v, u);
    siz[u] += siz[v];
    if (siz[hsn[u]] < siz[v]) hsn[u] = v;
  }
}

void dfs2(int u, int tp) {
  dfn[u] = ++ord;
  top[u] = tp;
  if (hsn[u]) dfs2(hsn[u], tp);
  for (auto&& v : g[u])
    if (v != fa[u] && v != hsn[u]) dfs2(v, v);
}

void add(int u, int v, int w) {
  while (top[u] != top[v]) {
    if (dep[top[u]] < dep[top[v]]) std::swap(u, v);
    fwk.add(dfn[top[u]], dfn[u], w);
    u = fa[top[u]];
  }
  if (dfn[u] > dfn[v]) std::swap(u, v);
  fwk.add(dfn[u], dfn[v], w);
}

int query(int u, int v) {
  int res = 0;
  while (top[u] != top[v]) {
    if (dep[top[u]] < dep[top[v]]) std::swap(u, v);
    res += fwk.query(dfn[top[u]], dfn[u]);
    u = fa[top[u]];
  }
  if (dfn[u] > dfn[v]) std::swap(u, v);
  return res + fwk.query(dfn[u], dfn[v]);
}

// int lca(int u, int v) {
//   if (u == v) return u;
//   int l = dfn[u] + 1, r = dfn[v], k = std::__lg(r - l + 1);
//   return std::min(st[k][l], st[k][r - (1 << k) + 1], cmp);
// }

// int dis(int u, int v) { return dep[u] + dep[v] - 2 * dep[lca(u, v)]; }
// bool in_path(int u, int x, int v) { return dis(u, v) == dis(u, x) + dis(x, v); }

void solve() {
  dfs(1);
  dfs2(1, 1);
  fwk.init();
//  for (int k = 1; (1 << k) <= n; ++k)
//    for (int l = 1, r = 1 << k; r <= n; ++l, ++r)
//      st[k][l] = std::min(st[k - 1][l], st[k - 1][l + (1 << (k - 1))], cmp);
  for (int s, t, ox, oy, r; T--;) {
    cin >> s >> t >> ox >> oy >> r;
    int u1 = s, v1 = (!ox ? s : t),
        u2 = t, v2 = (!oy ? t : s);
    add(u1, v1, 1);
    cout << query(u2, v2) << '\n';
    add(u1, v1, -1);
  }
}

}

namespace B2 {

std::set<int> st[N];

void solve() {
  for (int u = 1; u <= n; ++u)
    for (auto&& v : g[u]) st[u].insert(v);
  for (int s, t, ox, oy, r; T--; cout << '\n') {
    cin >> s >> t >> ox >> oy >> r;
    if (s == t)
      cout << 1;
    else if (!st[s].count(t))
      cout << 0;
    else {
      // WDF
      cout << 1;
    }
  }
}

}

namespace BF00 {

Vi subtree[N];
std::map<int, std::int8_t> mp[N];

int cmp(int u, int v) {
  if (u == v) return 0;
  int f = 1;
  if (u > v) {
    std::swap(u, v);
    f = -1;
  }
  if (mp[u].count(v)) return f * mp[u][v];
  auto& res = mp[u][v];
  int su = (int)subtree[u].size(),
      sv = (int)subtree[v].size();
  for (int i = 0; i < std::min(su, sv); ++i) {
    auto r = cmp(subtree[u][i], subtree[v][i]);
    if (r) return f * (res = r);
  }
  return f * (res = (su > sv ? 1 : su == sv ? 0 : -1));
}

void dfs(int u, int f = 0) {
  for (auto&& v : g[u])
    if (v != f) {
      dfs(v, u);
      subtree[u].push_back(v);
      for (auto&& x : subtree[v]) subtree[u].push_back(x);
    }
  std::sort(subtree[u].begin(), subtree[u].end(), [&](int u, int v) { return cmp(u, v) == 1; });
}

void solve() {
  for (int s, t, ox, oy, r; T--;) {
    cin >> s >> t >> ox >> oy >> r;
    for (int i = 1; i <= n; ++i) {
      mp[i].clear();
      subtree[i].clear();
    }
    dfs(s);
    int rk = 1;
    for (int i = 1; i <= n; ++i) rk += (cmp(i, t) == 1);
    cout << (rk <= r) << '\n';
  }
}

}

int my_main() {
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);

  cin.tie(nullptr);
  cin.sync_with_stdio(false);
  cin >> c >> n;
  for (int i = 1, u, v; i < n; ++i) {
    cin >> u >> v;
    g[u].push_back(v);
    g[v].push_back(u);
  }
  cin >> T;
  if (c == 1)
    A::solve();
  else if (c == 2)
    B1::solve();
  else if (c <= 4)
    B2::solve();
  else
    BF00::solve();

  return 0;
}

}  // namespace Farewell.

int main() { return Farewell::my_main(); }
