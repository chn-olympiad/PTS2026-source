#include <bits/stdc++.h>
using namespace std;

#define endl '\n'

namespace sub1 {
  void solve() {
    int n; cin >> n;
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; i++) {
      int u, v; cin >> u >> v;
      g[u].push_back(v), g[v].push_back(u);
    }
    int rt = 0;
    for (int i = 1; i <= n; i++) if (g[i].size() == n - 1)
      rt = i;
    int q; cin >> q;
    while (q--) {
      int s, t, ox, oy, lim; cin >> s >> t >> ox >> oy >> lim;
      vector<int> l, r;
      if (ox) l = {s, rt, t}; else l = {s};
      if (oy) r = {s, rt, t}; else r = {t};
      sort(l.begin(), l.end()), sort(r.begin(), r.end());
      l.erase(unique(l.begin(), l.end()), l.end());
      r.erase(unique(r.begin(), r.end()), r.end());

      auto calc = [&](int x, int y) {
        int rk = 0;
        if (x == rt) {
          if (y == rt) rk = 1;
          else rk = 2;
        } else {
          if (x == y) rk = 1;
          else if (y == rt) rk = 2;
          else rk = 3;
        }
        return rk <= lim;
      };

      int ans = 0;
      for (int i : l) for (int j : r)
        ans += calc(i, j);
      cout << ans << endl;
    }
  }
}

namespace sub2 {
  void solve() {
    int n; cin >> n;
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; i++) {
      int u, v; cin >> u >> v;
      g[u].push_back(v), g[v].push_back(u);
    }

    vector<vector<int>> f(20, vector<int>(n + 1));
    vector<int> dep(n + 1);
    function<void(int, int)> dfs = [&](int u, int fa) {
      f[0][u] = fa, dep[u] = dep[fa] + 1;
      for (int v : g[u]) if (v != fa)
        dfs(v, u);
    }; dfs(1, 0);

    for (int i = 1; i < 20; i++) for (int j = 1; j <= n; j++)
      f[i][j] = f[i - 1][f[i - 1][j]];

    auto lca = [&](int u, int v) {
      if (dep[u] < dep[v]) swap(u, v);
      for (int i = 19; ~i; i--) 
        if (dep[f[i][u]] >= dep[v]) u = f[i][u];
      if (u == v) return u;
      for (int i = 19; ~i; i--)
        if (f[i][u] != f[i][v]) u = f[i][u], v = f[i][v];
      return f[0][u];
    };
    auto dis = [&](int x, int y) {
      return dep[x] + dep[y] - dep[lca(x, y)] * 2 + 1;
    };

    int q; cin >> q;
    while (q--) {
      int s, t, ox, oy, lim; cin >> s >> t >> ox >> oy >> lim;
      if (ox == 0 && oy == 0) {
        cout << (s == t) << endl;
      } else if (ox == 1 && oy == 1) {
        cout << dis(s, t) << endl;
      } else cout << 1 << endl;
    }
  }
}

namespace sub3 {
  void solve() {

  }
}

namespace sub4 {
  void solve() {
    int n; cin >> n;
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; i++) {
      int u, v; cin >> u >> v;
      g[u].push_back(v), g[v].push_back(u);
    }

    vector<vector<int>> dep(n + 1, vector<int>(n + 1));
    vector<vector<int>> rk(n + 1, vector<int>(n + 1));
    for (int i = 1; i <= n; i++) {
      vector<vector<int>> son(n + 1);
      function<void(int, int)> dfs = [&](int u, int fa) {
        if (g[u].size() == 1) dep[i][u] = 1;
        for (int v : g[u]) if (v != fa) {
          dfs(v, u), dep[i][u] = max(dep[i][u], dep[i][v] + 1);
          son[u].push_back(v);
          //for (int x : son[v]) son[u].push_back(x);
        }
      }; dfs(i, 0);

      vector<int> ord(n + 1);
      iota(ord.begin(), ord.end(), 0);
      sort(ord.begin() + 1, ord.end(), [&](int u, int v) {
        return dep[i][u] > dep[i][v];
      });

      vector<int> num(n + 1);
      vector<vector<int>> val(n + 1);
      //cerr << "i : " << i << endl;
      for (int r = n; r >= 1;) {
        int l = r;
        while (l > 1 && dep[i][ord[l - 1]] == dep[i][ord[r]]) l--;
        // cerr << l << ' ' << r << endl;
        // cerr << "dep : " << dep[i][ord[r]] << endl;
        // cerr << "ord : "; for (int k = l; k <= r; k++) cerr << ord[k] << " \n"[k == r];
        for (int k = l; k <= r; k++) {
          int x = ord[k];
          for (int u : son[x]) val[x].push_back(num[u]);
          sort(val[x].begin(), val[x].end());
          reverse(val[x].begin(), val[x].end());
        }
        sort(ord.begin() + l, ord.begin() + r + 1, [&](int u, int v) {
          for (int i = 0; i < min(val[u].size(), val[v].size()); i++)
            if (val[u][i] != val[v][i]) return val[u][i] > val[v][i];
          return val[u].size() > val[v].size();
        });
        for (int k = r; k >= l; k--) {
          if (k == r) {
            num[ord[k]] = k;
          } else {
            int x = ord[k], y = ord[k + 1];
            if (val[x] == val[y]) num[x] = num[y];
            else num[x] = k;  
          }

          // if (i == 1) {
          //   int x = ord[k];
          //   cerr << "---" << endl;
          //   cerr << x << ' ' << dep[i][x] << ' ' << val[x].size() << endl;
          //   for (int i : val[x]) cerr << i << ' '; cerr << endl;
          //   cerr << "num : " << num[x] << endl;
          // }
        }
        r = l - 1;
      }

      //assert(ord[1] == i);

      for (int j = 1; j <= n; j++) {
        int cur = ord[j], pre = ord[j - 1];
        if (j != 1 && num[cur] == num[pre]) rk[i][cur] = rk[i][pre];
        else rk[i][cur] = j;
      }
    }

    // for (int i = 1; i <= n; i++) {
    //   for (int j = 1; j <= n; j++)
    //     cerr << rk[i][j] << " \n"[j == n];
    // }

    int q; cin >> q;
    for (int i = 1; i <= q; i++) {
      int s, t, ox, oy, lim; cin >> s >> t >> ox >> oy >> lim;
      cout << (rk[s][t] <= lim) << endl;
    }
  }
}

signed main() {
  ios::sync_with_stdio(0), cin.tie(0);

  freopen("industry.in", "r", stdin),
  freopen("industry.out", "w", stdout);

  int c; cin >> c;
  if (c == 1) sub1::solve();
  else if (c <= 2) sub2::solve();
  else if (c <= 4) sub3::solve();
  else sub4::solve();
}