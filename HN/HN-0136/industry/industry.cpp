/*
My English is very bad. Hope you can understand.

The only problem that n >= 1e5 and normal.
*/
#include<bits/stdc++.h>
using namespace std;

const int MAXN = 100005;

int __Case, n, m, ROOT = 1, dep[MAXN], f[17][MAXN];
vector<int> e[MAXN];

int A_f(int x, int y) {
  if(x == y) {
    return 1;
  }
  return (x == ROOT || y == ROOT ? 2 : 3);
}

void test2_dfs(int u, int fa) {
  f[0][u] = fa, dep[u] = dep[fa] + 1;
  for(int i = 1; i < 17; ++i) {
    f[i][u] = f[i - 1][f[i - 1][u]];
  }
  for(int v : e[u]) {
    if(v != fa) {
      test2_dfs(v, u);
    }
  }
}

int LCA(int u, int v) {
  if(dep[u] < dep[v]) {
    swap(u, v);
  }
  int d = dep[u] - dep[v];
  for(int i = 16; i >= 0; --i) {
    if((d >> i) & 1) {
      u = f[i][u];
    }
  }
  if(u == v) {
    return u;
  }
  for(int i = 16; i >= 0; --i) {
    if(f[i][u] != f[i][v]) {
      u = f[i][u], v = f[i][v];
    }
  }
  return f[0][u];
}

int main() {
  ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
  cin >> __Case >> n;
  for(int i = 1, u, v; i < n; ++i) {
    cin >> u >> v;
    e[u].emplace_back(v);
    e[v].emplace_back(u);
  }
  cin >> m;
  if(__Case == 1) {
    for(int i = 1; i <= n; ++i) {
      if(e[i].size() > 1) {
        ROOT = i;
        break;
      }
    }
    for(int i = 1, s, t, ox, oy, r; i <= m; ++i) {
      cin >> s >> t >> ox >> oy >> r;
      ox &= (s != t), oy &= (s != t);
      vector<int> vs, vt;
      vs.emplace_back(s), vt.emplace_back(t);
      if(ox) {
        vs.emplace_back(t);
        if(s != ROOT && t != ROOT) {
          vs.emplace_back(ROOT);
        }
      }
      if(oy) {
        vt.emplace_back(s);
        if(s != ROOT && t != ROOT) {
          vt.emplace_back(ROOT);
        }
      }
      int ans = 0;
      for(int x : vs) {
        for(int y : vt) {
          ans += (A_f(x, y) <= r);
        }
      }
      cout << ans << "\n";
    }
  }else/* if(__Case == 2)*/ {
    test2_dfs(1, 0);
    for(int i = 1, s, t, ox, oy, r; i <= m; ++i) {
      cin >> s >> t >> ox >> oy >> r;
      cout << (!ox && !oy ? (s == t) : !ox || !oy ? 1 : dep[s] + dep[t] - 2 * dep[LCA(s, t)] + 1) << "\n";
    }
  }
  return 0;
}
