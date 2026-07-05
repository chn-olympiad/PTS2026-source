#include <bits/stdc++.h>
using namespace std;
#ifdef LOCAL
#define debug(...) fprintf(stderr, ##__VA_ARGS__)
#else
#define debug(...) void(0)
#define endl "\n"
#endif
using LL = long long;
constexpr int N = 1e5 + 10;
uint64_t xorshift(uint64_t x) {
  x += 0xbeefbeefbeefdead;
  x ^= x << 13;
  x ^= x >> 7;
  x ^= x << 17;
  return x;
}
int cid, n, m;
basic_string<int> tr[N];
int siz[N], fa[N], son[N], rnk[N], dfn[N], cnt, top[N], dep[N];
void dfs(int u, int p) {
  siz[u] = 1, son[u] = 0, fa[u] = p, dep[u] = dep[p] + 1;
  for (int v : tr[u]) if (v != p) dfs(v, u), siz[u] += siz[v], siz[v] > siz[son[u]] && (son[u] = v);
}
void cut(int u, int topf) {
  top[u] = topf, dfn[u] = ++cnt, rnk[cnt] = u;
  if (son[u]) cut(son[u], topf);
  for (int v : tr[u]) if (v != fa[u] && v != son[u]) cut(v, v);
}
int lca(int u, int v) {
  for (; top[u] != top[v]; u = fa[top[u]]) {
//  if (dfn[u] < dfn[v]) swap(u, v);
    if (dep[top[u]] < dep[top[v]]) swap(u, v);
  }
  return dfn[u] < dfn[v] ? u : v;
}
int dist(int u, int v) {
  return dep[u] + dep[v] - 2 * dep[lca(u, v)];
}
template <class Func> void split(int u, int v, Func&& func) {
  while (u != v) {
    if (dep[u] < dep[v]) swap(u, v);
    func(u);
    u = fa[u];
  }
  func(u);
}
namespace sub58 {
  string ss[N];
  void dp(int u, int p) {
    vector<string> vec;
    for (int v : tr[u]) if (v != p) dp(v, u), vec.push_back(ss[v]);
    sort(vec.begin(), vec.end());
    ss[u] = '0';
    for (auto&& s : vec) ss[u] += s;
    ss[u] += '1';
  }
  void solve() {
    while (m--) {
      int s, t, ox, oy, r;
      cin >> s >> t >> ox >> oy >> r;
      // ox = oy = 0
      dp(s, 0);
      int rk = 1;
      for (int i = 1; i <= n; i++) rk += ss[i] < ss[t], debug("ss[%d] = %s\n", i, ss[i].c_str());
      debug("f(%d, %d) = %d\n", s, t, rk);
      cout << (rk <= r) << endl;
    }
  }
}
void solvet1() {
  int rt = 1;
  for (int i = 1; i <= n; i++) if (tr[rt].size() < tr[i].size()) rt = i;
  while (m--) {
    int s, t, ox, oy, r;
    cin >> s >> t >> ox >> oy >> r;
    vector<int> lhs, rhs;
    if (ox) split(s, t, [&](int x) { lhs.push_back(x); }); else lhs = {s};
    if (oy) split(s, t, [&](int x) { rhs.push_back(x); }); else rhs = {t};
    LL ans = 0;
    for (int x : lhs) for (int y : rhs) {
      int rk;
      if (x == rt) rk = y == rt ? 1 : 2;
      else rk = y == x ? 1 : y == rt ? 2 : 3;
      ans += rk <= r;
    }
    cout << ans << endl;
  }
}
void solvet2() {
  while (m--) {
    int s, t, ox, oy, r;
    cin >> s >> t >> ox >> oy >> r;
    cout << (ox && oy ? dist(s, t) + 1 : ox || oy ? 1 : s == t) << endl;
  }
}
namespace sub3 {
  set<int> st[N];
  uint64_t val[N];
  void dfs(int u, int p) {
    val[u] = 1;
    for (int v : tr[u]) if (v != p) dfs(v, u), val[u] += xorshift(val[v]);
  }
  void dfs2(int u, int p, uint64_t pre) {
    vector<uint64_t> vec;
    if (p) val[u] += xorshift(pre), vec.push_back(pre);
    for (int v : tr[u]) if (v != p) vec.push_back(val[v]), dfs2(v, u, val[u] - xorshift(val[v]));
    bool flag = false;
    for (int i = 1; i < (int)vec.size(); i++) flag |= vec[i] != vec[i - 1];
    if (!flag) for (int v : tr[u]) st[u].insert(v);
  }
  void solve() {
    dfs(1, 0);
    dfs2(1, 0, 0);
    fprintf(stderr, "sub3\n");
    while (m--) {
      int s, t, ox, oy, r;
      cin >> s >> t >> ox >> oy >> r;
      cout << (s == t || st[s].count(t)) << endl;
    }
  }
}
int main() {
#ifndef LOCAL
  cin.tie(nullptr)->sync_with_stdio(false);
#ifndef NF
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
#endif
#endif
  cin >> cid >> n;
  for (int i = 1, u, v; i < n; i++) cin >> u >> v, tr[u] += v, tr[v] += u;
  dfs(1, 0), cut(1, 1);
  cin >> m;
  if (cid == 1) return solvet1(), 0;
  if (cid == 2) return solvet2(), 0;
//if (3 <= cid && cid <= 4) return sub3::solve(), 0;
  if (5 <= cid && cid <= 8) return sub58::solve(), 0;
  sub58::solve();
  return 0;
}
