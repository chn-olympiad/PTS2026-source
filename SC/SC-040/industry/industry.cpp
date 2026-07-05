#include <bits/stdc++.h>
using namespace std;

ifstream inf("industry.in");
ofstream ouf("industry.out");

const int N = 1e5 + 7;

int cid;
int n; vector<int> adj[N];
int m;

namespace tree {
  int fa[N], dep[N];

  void dfs(int u, int fs) {
    fa[u] = fs;
    for (int v : adj[u]) if (v != fs) {
      dep[v] = dep[u] + 1;
      dfs(v, u);
    }
  }

  vector<int> path(int u, int v) {
    vector<int> nodes;
    while (u != v) {
      if (dep[u] < dep[v]) swap(u, v);
      nodes.emplace_back(u);
      u = fa[u];
    }
    nodes.emplace_back(u);
    return nodes;
  }

  int bak[N * 3], tot, bg[N], ed[N], dfn[N], pdfn, sz[N];
  void dfs2(int u, int fs) {
    dfn[u] = ++pdfn;
    sz[u] = 1;
    bak[++tot] = u, bg[u] = tot;
    for (int v : adj[u]) if (v != fs) {
      dfs2(v, u);
      sz[u] += sz[v];
      bak[++tot] = u;
    }
    bak[++tot] = u, ed[u] = tot;
  }
  int st[N * 3][32];
  int MIN(int a, int b) { return dfn[a] < dfn[b] ? a : b; }
  int qst(int l, int r) {
    int len = r - l + 1, lg = __lg(len), w = 1 << lg;
    return MIN(st[l][lg], st[r - w + 1][lg]);
  }
  int LCA(int u, int v) {
    if (dfn[u] > dfn[v]) swap(u, v);
    if (dfn[v] < dfn[u] + sz[u]) return u;
    return qst(bg[u], ed[v]);
  }
  int dist(int u, int v) { return dep[u] + dep[v] - 2 * dep[LCA(u, v)]; }

  void init_lca() {
    dfs2(1, 0);
    for (int i = 1; i <= tot; ++i) st[i][0] = bak[i];
    for (int j = 1; j <= __lg(tot); ++j)
      for (int i = 1; i + (1 << j) - 1 <= tot; ++i)
        st[i][j] = MIN(st[i][j - 1], st[i + (1 << (j - 1))][j - 1]);
  }
}

namespace chry {
  bool checker() {
    int mx_deg = 0;
    for (int i = 1; i <= n; ++i)
      mx_deg = max<int>(mx_deg, adj[i].size());
    return mx_deg == n - 1;
  }

  int core;

  int F(int x, int y) {
    if (x == core) { // 姝ゆ椂鎵€鏈夊彾瀛愪负 2锛屾牴涓?1
      return y == x ? 1 : 2;
    }
    // 姝ゆ椂鏍逛负 1锛屽彾瀛愪负 3锛宑ore 涓?2
    return y == x ? 1 : (y == core ? 2 : 3);
  }

  void main() {
    for (int i = 1; i <= n; ++i) if (adj[i].size() == n - 1) core = i;
    // cerr << "core=" << core << endl;
    for (int cas = 1; cas <= m; ++cas) {
      int s, t, ox, oy, r; inf >> s >> t >> ox >> oy >> r;
      vector<int> nst = ox ? tree::path(s, t) : vector<int>({s});
      vector<int> ned = oy ? tree::path(s, t) : vector<int>({t});
      int ans = 0;
      for (int st : nst) for (int ed : ned) ans += F(st, ed) <= r;
      ouf << ans << "\n";
    }
  }
}

namespace task2 {
  void main() {
    tree::init_lca();
    for (int cas = 1; cas <= m; ++cas) {
      int s, t, ox, oy, r; inf >> s >> t >> ox >> oy >> r;
      int ans = 0;
      if (ox == 0 && oy == 0) ans = s == t;
      else if (ox == 1 && oy == 1) ans = tree::dist(s, t) + 1;
      else ans = 1;
      ouf << ans << "\n";
    }
  }
}

namespace subB {
  int F[2007][2007];
  int mxdep[N], fa[N]; vector<int> bak[N];
  vector<int> sar[N];

  void dfs(int u, int fs) {
    mxdep[u] = 1, fa[u] = fs;
    for (int v : adj[u]) if (v != fs) {
      dfs(v, u);
      mxdep[u] = max(mxdep[u], mxdep[v] + 1);
    }
    bak[mxdep[u]].emplace_back(u);
  }

  void init(int root) {
    static int rk[2007];
    memset(rk, -1, sizeof(rk));
    for (int i = 1; i <= n; ++i) bak[i].clear();
    dfs(root, 0);
    int tot = 0;
    for (int d = 1; d <= n; ++d) {
      for (int x : bak[d]) {
        sar[x].clear();
        for (int y : adj[x]) if (y != fa[x]) {
          sar[x].emplace_back(rk[y]);
          assert(~rk[y]);
        }
        sort(sar[x].begin(), sar[x].end(), [&](int a, int b) { return a > b; });
      }
      stable_sort(bak[d].begin(), bak[d].end(), [&](int a, int b) { return sar[a] < sar[b]; });
      ++tot;
      for (int i = 0; i < bak[d].size(); ++i) {
        rk[bak[d][i]] = (i + 1 < bak[d].size() && sar[bak[d][i]] != sar[bak[d][i + 1]]) ? tot++ : tot;
      }
    }
    // assert(*min_element(rk + 1, rk + n + 1) != -1);
    vector<int> ord(n); iota(ord.begin(), ord.end(), 1);
    sort(ord.begin(), ord.end(), [&](int a, int b) { return rk[a] > rk[b]; });
    tot = 0;
    for (int i = 0; i < n; ++i) {
      if (i && rk[ord[i]] == rk[ord[i - 1]]) F[root][ord[i]] = F[root][ord[i - 1]];
      else F[root][ord[i]] = i + 1;
    }
    assert(F[root][root] == 1);
  }

  void main() {
    // cerr << (vector<int>({2}) < vector<int>({1, 1, 1})) << endl;
    for (int i = 1; i <= n; ++i) init(i);
    for (int cas = 1; cas <= m; ++cas) {
      int s, t, ox, oy, r; inf >> s >> t >> ox >> oy >> r;
      ouf << (F[s][t] <= r) << "\n";
      // if (cas == 454) cerr << F[s][t] << " " << r << endl;
    }
  }
}

namespace work {
  void main() {
    inf >> cid;
    inf >> n;
    for (int i = 1; i < n; ++i) {
      int u, v; inf >> u >> v;
      adj[u].emplace_back(v);
      adj[v].emplace_back(u);
    }
    inf >> m;
    tree::dfs(1, 0);
    if (chry::checker()) chry::main();
    else if (cid == 2) task2::main();
    else if (n <= 2000) subB::main();
  }
}

int main() {
  ios::sync_with_stdio(false), inf.tie(nullptr);
  work::main();
  ouf.flush();
  return 0;
}