#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<int, int>;

constexpr int N = 1e5 + 5;
int n, Q;
vector<int> G[N];
struct Query { int s, t, ox, oy, r; } q[N];

namespace Small {
  vector<int> f[N];
  void dfs(int u, int fa) {
    vector<int>().swap(f[u]);
    int t = 0;
    for (int v : G[u]) {
      if (v == fa) continue;
      dfs(v, u);
    }
    sort(G[u].begin(), G[u].end(), [](int x, int y) {
      return f[x] > f[y];
    });
    f[u].push_back(0);
    for (int v : G[u]) {
      if (v == fa) continue;
      for (int x : f[v]) {
        f[u].push_back(x + 1);
      }
    }
  }
  int fa[N];
  vector<int> g[N];
  void DFS(int u) {
    for (int v : G[u]) {
      if (v == fa[u]) continue;
      fa[v] = u;
      bool fl = false;
      g[v].push_back(0);
      for (int t : G[u]) {
        if (t == fa[u] || t == v) continue;
        if (!fl && g[u] > f[t]) {
          fl = true;
          for (int x : g[u]) {
            g[v].push_back(x + 1);
          }
        }
        for (int x : f[t]) {
          g[v].push_back(x + 1);
        }
      }
      if (!fl) {
        for (int x : g[u]) {
          g[v].push_back(x + 1);
        }
      }
      DFS(v);
    }
  }

  int inv[N];
  void solve() {
    dfs(1, -1), DFS(1);
    for (int i = 1; i <= Q; i++) {
      auto [s, t, ox, oy, r] = q[i];
      // assert(ox == 0 && oy == 0);
      // dfs(s, -1);
      for (int x = s; x != 1; x = fa[x]) {
        inv[fa[x]] = x;
      }
      int rk = 1;
      for (int z = 1; z <= n; z++) {
        // rk += f[z] > f[t];
        if (z == s) { 
          if (t != s) rk++;
          continue;
        }
        rk += (inv[z] ? g[inv[z]] : f[z]) > (inv[t] ? g[inv[t]] : f[t]);
      }
      cout << (rk <= r) << "\n";
      for (int x = s; x != 1; x = fa[x]) {
        inv[fa[x]] = 0;
      }
    }
    // cerr << clock() * 1e3 / CLOCKS_PER_SEC << "\n";
  }
}
namespace Flower {
  int rt;
  vector<int> get(int u, int v) {
    if (u == v) return {u};
    vector<int> p = {u, v};
    if (u != rt && v != rt) p.push_back(rt);
    return p;
  }
  void solve() {
    for (int i = 1; i <= n; i++) {
      if (G[i].size() > 1) {
        rt = i; break;
      }
    }
    for (int i = 1; i <= Q; i++) {
      auto [s, t, ox, oy, r] = q[i];
      vector<int> X, Y;
      if (ox == 0) X = {s};
      else X = get(s, t);
      if (oy == 0) Y = {t};
      else Y = get(s, t);
      int ans = 0;
      for (int x : X) {
        for (int y : Y) {
          int rk = 0;
          if (x == rt) rk = (y == rt ? 1 : 2);
          else rk = (y == rt ? 2 : (y == x ? 1 : 3));
          ans += (rk <= r);
        }
      }
      cout << ans << "\n";
    }
  }
}
namespace R1 {
  int anc[N][20], dep[N];
  void dfs(int u, int fa) {
    for (int i = 1; i < 20; i++) {
      anc[u][i] = anc[anc[u][i - 1]][i - 1];
    }
    for (int v : G[u]) {
      if (v == fa) continue;
      dep[v] = dep[u] + 1;
      anc[v][0] = u;
      dfs(v, u);
    }
  }
  int lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    while (dep[u] != dep[v]) u = anc[u][__lg(dep[u] - dep[v])];
    if (u == v) return u;
    for (int i = 19; i >= 0; i--) {
      if (dep[u] - (1 << i) < 0) continue;
      if (anc[u][i] == anc[v][i]) continue;
      u = anc[u][i], v = anc[v][i];
    }
    return anc[u][0];
  }
  void solve() {
    dfs(1, -1);
    for (int i = 1; i <= Q; i++) {
      auto [s, t, ox, oy, r] = q[i];
      if (ox == 1 && oy == 1) {
        cout << dep[s] + dep[t] - 2 * dep[lca(s, t)] + 1 << "\n";
      } else if (ox == 0 && oy == 0) {
        cout << (s == t) << "\n";
      } else {
        cout << 1 << "\n";
      }
    }
  }
}

int main() {
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
  ios::sync_with_stdio(false);
  cin.tie(nullptr), cout.tie(nullptr);

  int task; cin >> task;
  cin >> n;
  for (int i = 1; i < n; i++) {
    int u, v; cin >> u >> v;
    G[u].push_back(v), G[v].push_back(u);
  }
  cin >> Q;
  for (int i = 1; i <= Q; i++) {
    cin >> q[i].s >> q[i].t >> q[i].ox >> q[i].oy >> q[i].r;
  }
  if (task == 1)
    return Flower::solve(), 0;
  if (task == 2)
    return R1::solve(), 0;
  // if (5 <= task && task <= 8)
  return Small::solve(), 0;
}
// g++ -o T industry.cpp -O2 -std=gnu++14 -fsanitize=undefined,address