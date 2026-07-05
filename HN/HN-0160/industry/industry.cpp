#include<bits/stdc++.h>
#define rep(i,l,r) for (int i = l; i <= r; i ++)
#define rrp(i,l,r) for (int i = l; i >= r; i --)
using namespace std;
const int N = 5e5 + 5;

int Cid;
int n;
vector<int> g[N];

namespace sub1 {
  int root;
  int F(int x, int y) {
    if (x == y) return 1;
    if (x == root || y == root) return 2;
    return 3;
  }
  int count(vector<int> &x, vector<int> &y, int r) {
    int ans = 0;
    for (auto i : x) for (auto j : y) ans += (F(i, j) <= r);
    return ans;
  }
  void main() {
    rep (i, 1, n) if (g[i].size() == n - 1) root = i;
    int m; cin >> m;
    rep (i, 1, m) {
      int s, t, ox, oy, r;
      cin >> s >> t >> ox >> oy >> r;
      vector<int> S(1, s), T(1, t), ST(1, s);
      if (t != s) {
        ST.push_back(t);
        if (t != root && s != root) ST.push_back(root);
      }
      cout << count(ox ? ST : S, oy ? ST : T, r) << '\n';
    }
  }
}

namespace sub2 {
  int mi[22][N], dfn[N], tot, dep[N];
  int get(int x, int y) { return dfn[x] < dfn[y] ? x : y; }
  void dfs(int x, int fa) {
    mi[0][dfn[x] = ++ tot] = fa, dep[x] = dep[fa] + 1;
    for (auto y : g[x]) if (y != fa) dfs(y, x);
  }
  int lca(int x, int y) {
    if (x == y) return x;
    if ((x = dfn[x]) > (y = dfn[y])) swap(x, y);
    int p = __lg(y - x ++); return get(mi[p][x], mi[p][y - (1 << p) + 1]);
  }
  int dis(int x, int y) {
    return dep[x] + dep[y] - 2 * dep[lca(x, y)];
  }
  void main() {
    tot = 0, dfs(1, 0);
    rep (i, 1, __lg(n)) rep (j, 1, n - (1 << i) + 1)
      mi[i][j] = get(mi[i - 1][j], mi[i - 1][j + (1 << i-1)]);
    int m; cin >> m;
    rep (i, 1, m) {
      int s, t, ox, oy, r;
      cin >> s >> t >> ox >> oy >> r;
      int ans = (ox || oy || (s == t));
      if (ox && oy) ans += dis(s, t);
      cout << ans << '\n';
    }
  }
}

namespace sub3 {
  const int M = 2005;
  int b[M][M], fa[M];
  vector<int> hg[M];
  int get(int x, int y) {
    if (x == y) return b[x][y] = 0;
    if (b[x][y] != -2) return b[x][y];
    int p = hg[x].size(), q = hg[y].size();
    rep (i, 0, min(p, q) - 1) {
      int c = get(hg[x][i], hg[y][i]);
      if (c) return b[x][y] = c;
    }
    return b[x][y] = (p > q) - (p < q);
  }
  int f[M][M], st[N], tp;
  void dfs(int x) {
    rep (i, 1, tp) hg[st[i]].push_back(x);
    st[++ tp] = x;
    for (auto y : g[x]) if (y != fa[x]) fa[y] = x, dfs(y);
    -- tp;
    sort(hg[x].begin(), hg[x].end(), [&](int x, int y) {
      return get(x, y) == 1;
    });
  }
  void work(int root) {
    // rep (i, 0, n) rep (j, 0, n) b[i][j] = -2;
    rep (i, 1, n) hg[i].clear();
    tp = 0;
    fa[root] = 0, dfs(root);
    rep (i, 1, n) f[root][i] = count(b[i] + 1, b[i] + 1 + n, -1) + 1;
  }
  void main() {
    tp = 0;
    rep (i, 1, n) rep (j, 1, n) b[i][j] = -2;
    rep (i, 1, n) work(i);
    int m; cin >> m;
    rep (i, 1, m) {
      int s, t, ox, oy, r;
      cin >> s >> t >> ox >> oy >> r;
      // cerr << f[s][t] << '\n';
      cout << (f[s][t] <= r) << '\n';
    }
  }
}

namespace sub4 {
  const int M = 4005, bx = 7891, by = 7813, mod = 998244353;
  int b[M][M], fa[M];
  vector<int> hg[M], gg[M], hg2[M];
  int h[M];
  int get(int x, int y) {
    // if (x == 5 && y == 6) 
      // cerr << "compare " << x << ' ' << y << '\n';
    if (b[x][y] != -2) return b[x][y];
    if (x == 0 || y == 0) return b[x][y] = (x == 0) - (y == 0);
    if (x == y) return b[x][y] = 0;
    int p = hg[x].size(), q = hg[y].size();
    // if (x == 5 && y == 6) cerr << p << ' ' << q << '\n';
    // rep (i, 0, min(p, q) - 1) {
    //   int c = get(hg[x][i], hg[y][i]);
    //   if (c) return b[x][y] = c;
    // }
    // return b[x][y] = (p > q) - (p < q);
    int lt = -1, rt = min(p, q);
    while (lt + 1 < rt) {
      int mid = lt + rt >> 1;
      if (hg2[x][mid] != hg2[y][mid]) rt = mid;
      else lt = mid;
    }
    if (rt < min(p, q)) return b[x][y] = get(hg[x][rt], hg[y][rt]);
    return b[x][y] = (p > q) - (p < q);
  }
  int f[M][M];
  void dfs1(int x) {
    for (auto y : g[x]) if (y != fa[x]) 
      gg[x].push_back(y);
    vector<int> ng = gg[x]; 
    if (fa[x]) ng.push_back(x + n);
    for (auto y : g[x]) if (y != fa[x]) {
      gg[y + n] = ng, gg[y + n].erase(find(gg[y + n].begin(), gg[y + n].end(), y));
    }
    for (auto y : g[x]) if (y != fa[x]) fa[y] = x, dfs1(y);
  }
  int in[M];
  vector<int> tr[M];
  void work() {
    dfs1(1);
    int m = 2 * n;
    rep (i, 1, m) for (auto j : gg[i]) tr[j].push_back(i), ++ in[i];
    queue<int> Q;
    rep (i, 1, m) if (in[i] == 0) Q.push(i);
    vector<int> ord;
    while (Q.size()) {
      int x = Q.front(); Q.pop();
      ord.push_back(x);
      for (auto j : tr[x]) if (-- in[j] == 0) Q.push(j);
      // cerr << x << '\n';
    }
    // assert(ord.size() == m);
    // cerr << "fuck u\n";
    mt19937 rnd(time(0));
    static int coef[M];
    rep (i, 0, m) coef[i] = rnd() % mod;
    for (auto i : ord) {
      for (auto j : gg[i]) 
        hg[i].insert(hg[i].end(), hg[j].begin(), hg[j].end()), 
        hg[i].push_back(j);
      sort(hg[i].begin(), hg[i].end(), [&](int x, int y) {
        return get(x, y) == 1;
      });
      h[i] = 0, hg2[i].reserve(hg[i].size());
      int cnt = 0;
      for (auto j : hg[i]) {
        h[i] = (h[i] + 1LL * h[j] * coef[++ cnt]) % mod, hg2[i].push_back(h[i]);
      }
    }
    // rep (i, 1, m) {
    //   cerr << ":::" << i << '\n';
    //   for (auto j : hg[i]) cerr << j << ' ';
    //   cerr << '\n';
    // }
    // cerr << "fuck u2\n";
    auto solve = [&](int root) {
      // cerr << "solving " << root << '\n';
      static int id[M], p[M];
      rep (i, 1, n) id[i] = p[i] = i;
      id[root] = 0;
      for (int u = root; u != 1; u = fa[u])
        id[fa[u]] = u + n;
      // rep (i, 1, n) cerr << id[i] << " \n"[i == n];
      sort(p + 1, p + 1 + n, [&](int x, int y) {
        return get(id[x], id[y]) == 1;
      });
      int now = id[p[1]], sum = 1;
      // cerr << get(id[1], id[2]) << '\n';
      rep (i, 1, n) {
        // cerr << p[i] << " \n"[i == n];
        sum += (get(now, id[p[i]]) == 1);
        f[root][p[i]] = sum, now = id[p[i]];
      }
    };
    rep (i, 1, n) solve(i);
  }
  void main() {
    rep (i, 0, 2 * n) rep (j, 0, 2 * n) b[i][j] = -2;
    work();
    int m; cin >> m;
    rep (i, 1, m) {
      int s, t, ox, oy, r;
      cin >> s >> t >> ox >> oy >> r;
      // cerr << f[s][t] << '\n';
      cout << (f[s][t] <= r) << '\n';
    }
  }
}

void fakemain() {
  cin >> n;
  rep (i, 1, n - 1) {
    int u, v; cin >> u >> v;
    g[u].push_back(v), g[v].push_back(u);
  }
  if (Cid == 1) sub1::main();
  if (Cid == 2) sub2::main();
  if (5 <= Cid && Cid <= 6) sub3::main();
  if (7 <= Cid && Cid <= 8) sub4::main();
  rep (i, 1, n) g[i].clear();
}

signed main() {
  ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
  int T = 1;
  cin >> Cid; //>> T;
  while (T --) fakemain();
  return 0;
}