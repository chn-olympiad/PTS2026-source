#include <bits/stdc++.h>
using namespace std;
constexpr int N = 1e5 + 9;
int n, m, fa[N], dep[N], cnt[N], mi[20][N], dfn[N], idx, ans[N], sz[N];
vector<int> es[N], sn[N];
vector<tuple<int, int, int>> vec[N];
map<pair<int, int>, int> mp;
void dfs(int x, int ff) {
  fa[x] = ff, dep[x] = dep[ff] + 1, mi[0][dfn[x] = ++idx] = ff;
  for (int y : es[x])
    if (y ^ ff) dfs(y, x);
}
void dfs1(int x, int ff) {
  vector<int> ().swap(sn[x]), sz[x] = 1;
  for (int y : es[x])
    if (y ^ ff) sn[x].push_back(y), dfs1(y, x), sz[x] += sz[y];
}
int get(int x, int y) { return dfn[x] < dfn[y] ? x : y; }
int lca(int x, int y) {
  if (x == y) return x;
  if ((x = dfn[x]) > (y = dfn[y])) swap(x, y);
  int d = __lg(y - ++x + 1);
  return get(mi[d][x], mi[d][y - (1 << d) + 1]);
}
int comp(int x, int y) {
  if (x == y) return 0;
  if (mp[{x, y}]) return mp[{x, y}];
  int p = sn[x].size(), q = sn[y].size();
  if (!p || !q) {
    if (p == q) return 0;
    if (p < q) return -1;
    if (p > q) return 1;
  }
  stable_sort(sn[x].begin(), sn[x].end(), [&](int l, int r) -> bool {
    return comp(l, r) == 1;
  });
  stable_sort(sn[y].begin(), sn[y].end(), [&](int l, int r) -> bool {
    return comp(l, r) == 1;
  });
  for (int i = 0; i < p && i < q; ++i) {
    if (comp(sn[x][i], sn[y][i]) == 1) return mp[{x, y}] = 1;
    if (comp(sn[x][i], sn[y][i]) == -1) return mp[{x, y}] = -1;
  }
  if (p == q) return mp[{x, y}] = 0;
  if (p < q) return mp[{x, y}] = -1;
  if (p > q) return mp[{x, y}] = 1;
}
void dfs3(int x, int ff) {
  sort(es[x].begin(), es[x].end(), [&](int l, int r) -> bool { return comp(l, r) == 1; });
  for (int y : es[x])
    if (y ^ ff) dfs3(y, x);
}
void dfs2(int x, int ff) {
  sz[ff] = n - sz[x];
  sort(es[x].begin(), es[x].end(), [&](int l, int r) -> bool { return sz[l] > sz[r]; });
  int mx = es[x][0];
  // cerr << sz[x] << '\n';
  for (auto [t, r, i] : vec[x]) {
    if (t == x) ans[i] = 1;
    else if (r == 1) ans[i] = 0;
    else ans[i] = ((comp(t, mx) >= 0));
  }
  for (int y : es[x]) {
    if (y ^ ff) {
      dfs2(y, x);
    }
  }
}
signed main() {
  cin.tie(nullptr)->sync_with_stdio(false);
#ifndef LOCAL
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
#endif
  int cc;
  cin >> cc >> n;
  for (int i = 1, x, y; i < n; ++i) {
    cin >> x >> y;
    ++cnt[x], ++cnt[y];
    es[x].push_back(y), es[y].push_back(x);
  }
  if (cc == 1) {
    int rt = 1;
    for (int i = 1; i <= n; ++i)
      if (cnt[i] == n - 1) rt = i;
    dfs(rt, 0);
    cin >> m;
    while (m--) {
      int s, t, ox, oy, r;
      cin >> s >> t >> ox >> oy >> r;
      vector<int> p;
      int u = s, v = t;
      while (u != v) {
        if (dep[u] < dep[v]) swap(u, v);
        p.push_back(u);
        // cerr << u << ' ';
        u = fa[u];
      }
      // cerr << '\n';
      p.push_back(u);
      vector<int> X = {s}, Y = {t};
      if (ox) X = p;
      if (oy) Y = p;
      int ans = 0;
      for (int x : X)
        for (int y : Y) {
          if (x == rt) {
            if (y == x) ans += 1 <= r;
            else ans += 2 <= r;
          }
          else {
            if (y == x) ans += 1 <= r;
            else if (y == rt) ans += 2 <= r;
            else ans += 3 <= r;
          }
        }
      cout << ans << '\n';
    }
    return 0;
  }
  if (cc == 2) {
    dfs(1, 0);
    for (int i = 1; i < 20; ++i)
      for (int j = 1; j + (1 << i) - 1 <= n; ++j) mi[i][j] = get(mi[i - 1][j], mi[i - 1][j + (1 << (i - 1))]);
    cin >> m;
    while (m--) {
      int s, t, ox, oy, r;
      cin >> s >> t >> ox >> oy >> r;
      int f = lca(s, t);
      int d = dep[s] + dep[t] - dep[f] - dep[fa[f]];
      if (ox == 0 && oy == 0) cout << (s == t) << '\n';
      else if (ox == 1 && oy == 0) cout << 1 << '\n';
      else if (ox == 0 && oy == 1) cout << 1 << '\n';
      else cout << d << '\n';
    }
    return 0;
  }
  // if (3 <= cc && cc <= 4) {
  //   dfs1(1, 0);
  //   cin >> m;
  //   for (int i = 1; i <= m; ++i) {
  //     int s, t, ox, oy, r;
  //     cin >> s >> t >> ox >> oy >> r;
  //     vec[s].emplace_back(t, r, i);
  //   }
  //   dfs3(1, 0);
  //   dfs2(1, 0);
  //   for (int i = 1; i <= m; ++i) cout << ans[i] << '\n';
  //   return 0;
  // }
  // if (3 <= cc && cc <= 11) {
  dfs1(1, 0);
  cin >> m;
  while (m--) {
    map<pair<int, int>, int>().swap(mp);
    int s, t, ox, oy, r;
    cin >> s >> t >> ox >> oy >> r;
    dfs1(s, 0);
    int k = 1;
    for (int i = 1; k <= r && i <= n; ++i) {
      if (i ^ t) k += comp(i, t) == 1;
    }
    cout << (k <= r) << '\n';
  }
  return 0;
  // }
}