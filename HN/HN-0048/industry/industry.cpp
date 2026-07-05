#include <iostream> 
#include <vector>
#include <algorithm>

using namespace std;

void file () {
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
}

int cid;

namespace solveA {
  const int kN = 1e5 + 5; 

  int n; 
  int deg[kN];
  int m, r; 

  vector<int> get_path (int x, int y) {
    if (x == y) return vector<int>{x};
    if (x == r || y == r) return vector<int>{r, x ^ y ^ r};
    return vector<int>{x, r, y};
  }

  int f (int x, int y) {
    if (x == y) return 1; 
    if (x == r || y == r) return 2;
    return 3;
  }

  void main () {
    cin >> n;
    for (int i = 1; i < n; ++i) {
      int x, y;
      cin >> x >> y;
      ++deg[x], ++deg[y];
    }
    for (int i = 1; i <= n; ++i) {
      if (deg[i] == n - 1) {
        r = i; 
      }
    }
    cin >> m; 
    while (m--) {
      int s, t, ox, oy, r;
      cin >> s >> t >> ox >> oy >> r; 
      vector<int> X, Y;
      if (!ox) X.push_back(s);
      else X = get_path(s, t);
      if (!oy) Y.push_back(t);
      else Y = get_path(s, t);
      int ans = 0;
      for (auto x : X) {
        for (auto y : Y) {
          ans += f(x, y) <= r; 
        }
      }
      cout << ans << '\n';
    }
  }
}

namespace solveB {
  const int kN = 1e5 + 5; 
  const int M = 17;

  int n, m;
  vector<int> e[kN];
  int fa[kN], dep[kN], anc[kN][M];

  void dfs (int u) {
    anc[u][0] = fa[u];
    for (int k = 1; k < M; ++k) {
      anc[u][k] = anc[anc[u][k - 1]][k - 1];
    }
    for (auto v : e[u]) {
      if (v != fa[u]) {
        fa[v] = u;
        dep[v] = dep[u] + 1;
        dfs(v);
      }
    }
  }

  int lca (int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    for (int k = M - 1; ~k; --k) {
      if (dep[u] - dep[v] >= (1 << k)) {
        u = anc[u][k];
      }
    }
    if (u == v) return u; 
    for (int k = M - 1; ~k; --k) {
      if (anc[u][k] != anc[v][k]) {
        u = anc[u][k], v = anc[v][k];
      }
    }
    return fa[u];
  }

  int dis (int u, int v) {
    return dep[u] + dep[v] - dep[lca(u, v)] * 2;
  }
  
  void main () {
    cin >> n;
    for (int i = 1; i < n; ++i) {
      int u, v;
      cin >> u >> v;
      e[u].push_back(v);
      e[v].push_back(u);
    }
    dfs(1);
    cin >> m; 
    while (m--) {
      int s, t, p, q, r;
      cin >> s >> t >> p >> q >> r;
      if (!p && !q) {
        cout << (s == t) << '\n';
      }
      else if (!p || !q) {
        cout << 1 << '\n';
      }
      else {
        cout << dis(s, t) + 1 << '\n';
      }
    }
  }
}

namespace solveC {
  const int kN = 1e5 + 5; 
  
  int n, m;
  vector<int> e[kN];
  vector<int> ans[kN];
  int fa[kN];
  int f[kN][2], g[kN];
  string str[kN];

  void dfs (int u) {
    f[u][0] = f[u][1] = 0; 
    for (auto v : e[u]) {
      if (v != fa[u]) {
        fa[v] = u;
        dfs(v);
        int d = f[v][0] + 1;
        if (d > f[u][0]) {
          f[u][1] = f[u][0], f[u][0] = d; 
        }
        else {
          f[u][1] = max(f[u][1], d);
        }
      }
    }
  }

  void dfs2 (int u) {
    for (auto v : e[u]) {
      if (v != fa[u]) {
        g[v] = max(g[v], g[u] + 1);
        int d = (f[v][0] + 1 == f[u][0] ? f[u][1] : f[u][0]) + 1;
        g[v] = max(g[v], d);
        dfs2(v);
      }
    }
  }

  void dfs3 (int u, int r) {
    vector<string> ls;
    for (auto v : e[u]) {
      if (v != r) {
        dfs3(v, u);
        ls.push_back(str[v]);
      }
    }
    sort(ls.begin(), ls.end());
    str[u].push_back('(');
    for (auto s : ls) {
      for (auto i : s) {
        str[u].push_back(i);
      }
    }
    str[u].push_back(')');
  }

  void main () {
    cin >> n; 
    for (int i = 1; i < n; ++i) {
      int u, v;
      cin >> u >> v;
      e[u].push_back(v);
      e[v].push_back(u);
    }
    dfs(1);
    dfs2(1);
    int c = 0; 
    for (int i = 1; i <= n; ++i) {
      if (g[i] > f[i][0]) {
        ans[i].push_back(fa[i]);
      }
      else if (f[i][0] > max(f[i][1], g[i])) {
        for (auto v : e[i]) {
          if (v != fa[i] && f[v][0] + 1 == f[i][0]) {
            ans[i].push_back(v);
            break;
          } 
        }
      }
      else {
        c = i;
      }
    }
    if (c) {
      dfs3(c, 0);
      string mi = ")";
      for (auto v : e[c]) {
        mi = min(mi, str[v]);
      }
      for (auto v : e[c]) {
        if (str[v] == mi) {
          ans[c].push_back(v);
        }
      }
    }
    cin >> m;
    while (m--) {
      int s, t, ox, oy, r;
      cin >> s >> t >> ox >> oy >> r;
      int fl = 0; 
      for (auto i : ans[s]) {
        if (t == i) {
          fl = 1;
        } 
      }
      cout << fl << '\n';
    }
  }
}

namespace solveD {
  const int kN = 2e3 + 5;
  
  int n, m;
  vector<int> e[kN];
  string str[kN];
  int ans[kN];

  struct qry {
    int s, t, r;
  } q[kN];

  void dfs (int u, int r) {
    vector<string> ls;
    for (auto v : e[u]) {
      if (v != r) {
        dfs(v, u);
        ls.push_back(str[v]);
      } 
    }
    sort(ls.begin(), ls.end());
    str[u].clear();
    str[u].push_back('(');
    for (auto s : ls) {
      for (auto c : s) {
        str[u].push_back(c);
      }
    }
    str[u].push_back(')');
  }

  void main () {
    cin >> n;
    for (int i = 1; i < n; ++i) {
      int u, v;
      cin >> u >> v;
      e[u].push_back(v);
      e[v].push_back(u);
    }
    cin >> m;
    for (int i = 1; i <= m; ++i) {
      int zero;
      cin >> q[i].s >> q[i].t >> zero >> zero >> q[i].r;
    }
    for (int r = 1; r <= n; ++r) {
      dfs(r, 0);
      for (int i = 1; i <= m; ++i) {
        if (q[i].s == r) {
          int rnk = 1;
          for (int j = 1; j <= n; ++j) {
            rnk += str[j] < str[q[i].t];
          }
          if (rnk <= q[i].r) ans[i] = 1;  
        }
      }
    }
    for (int i = 1; i <= m; ++i) {
      cout << ans[i] << '\n';
    } 
  }
}

void fakemain () {
  if (cid == 1) return solveA::main();
  if (cid == 2) return solveB::main();
  if (cid <= 4) return solveC::main();
  if (cid <= 8) return solveD::main();
}

int main () {
  file();
  cin.tie(0)->sync_with_stdio(0);
  cin >> cid;
  fakemain();
  return 0; 
}