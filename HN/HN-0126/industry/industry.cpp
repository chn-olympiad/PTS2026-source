#include <bits/stdc++.h>
#define vclear(x) vector<int>().swap(x)

using namespace std;

const int MAXN = 1e5 + 5, N = 2003;

vector<int> g[MAXN];
int subtask, T, n, rnk[N][N], fa[MAXN][20], dep[MAXN];

namespace Solution1 {

  vector<int> node[MAXN], ve[MAXN];
  int m, dep[MAXN], a[MAXN];

  void dfs(int x, int fx) {
    dep[x] = 0;
    for (auto y : g[x]) {
      if (y != fx) {
        dfs(y, x), dep[x] = max(dep[x], dep[y] + 1);
      }
    }
    node[dep[x]].push_back(x);
  }

  /*void work(int root, vector<int> &node, int x) {
    if (node.empty()) return ;
    vector<int> tnode;
    for (auto u : node) {
      if (ve[u].size() == x) {
        m--;
      } else {
        tnode.push_back(u);
      }
    }
    for (auto u : node) {
      if (ve[u].size() == x) rnk[root][u] = m + 1;
    }
    sort(tnode.begin(), tnode.end(), [&](int u, int v) {
      return ve[u][x] < ve[v][x];
    });
    vclear(node);
    for (int i = 0; i < tnode.size(); i++) {
      int u = tnode[i];
      if (i && ve[u][x] > ve[tnode[i - 1]][x]) {
        work(root, node, x + 1), vclear(node);
      }
      node.push_back(u);
    }
    work(root, node, x + 1);
  }*/

  void work(int root, vector<int> &node) {
    sort(node.begin(), node.end(), [](int u, int v) {
      return ve[u] < ve[v];
    });
    for (int i = 0, j = 0; i < node.size(); ) {
      for (; j < node.size() && ve[node[i]] == ve[node[j]]; j++, m--);
      for (; i < j; i++) rnk[root][node[i]] = m + 1;
    }
  }

  void solve(int r) {
    m = n, dfs(r, 0);
    for (int i = 0; i <= dep[r]; i++) {
      for (auto u : node[i]) {
        vclear(ve[u]);
        for (auto v : g[u]) {
          if (dep[v] > dep[u]) continue;
          ve[u].push_back(rnk[r][v]);
          for (auto x : ve[v]) ve[u].push_back(rnk[r][x]);
        }
        sort(ve[u].begin(), ve[u].end(), greater<int>());
      }
      work(r, node[i]), vclear(node[i]);
    }
    /*if (r > 1) return ;
    //cout << ve[4].size() << ' ' << ve[9].size() << ' ' << g[8].size() << ' ' << g[9].size() << " | ";
    for (int i = 1; i <= n; i++) {
      cout << rnk[r][i] << ' ';
    }
    cout << '\n';*/
  }

  void Solve() {
    for (int i = 1; i <= n; i++) a[i] = i;
    for (int i = 1; i <= n; i++) {
      solve(i);
    }
    cin >> T;
    for (int x, y, opx, opy, r; T--; ) {
      cin >> x >> y >> opx >> opy >> r;
      cout << (rnk[x][y] <= r) << '\n';
    }
  }
}

void dfs(int x, int fx) {
  dep[x] = dep[fx] + 1, fa[x][0] = fx;
  for (int i = 1; i < 17; i++) {
    fa[x][i] = fa[fa[x][i - 1]][i - 1];
  }
  for (auto y : g[x]) {
    if (y != fx) {
      dfs(y, x);
    }
  }
}

int Lca(int u, int v) {
  if (dep[u] > dep[v]) swap(u, v);
  for (int k = dep[v] - dep[u], i = 0; i < 17; i++) {
    if ((k >> i) & 1) v = fa[v][i];
  }
  if (u == v) return u;
  for (int i = 16; i >= 0; i--) {
    if (fa[u][i] != fa[v][i]) u = fa[u][i], v = fa[v][i];
  }
  return fa[u][0];
}

int Dis(int u, int v) {
  return dep[u] + dep[v] - dep[Lca(u, v)] * 2;
}

void solve() {
  cin >> T, dfs(1, 0);
  for (int x, y, opx, opy, r; T--; ) {
    cin >> x >> y >> opx >> opy >> r;
    if (!opx) {
      if (!opy) {
        cout << (x == y);
      } else {
        cout << 1;
      }
    } else {
      if (!opy) {
        cout << 1;
      } else {
        cout << Dis(x, y) + 1;
      }
    }
    cout << '\n';
  }
}

int F1(int root, int x, int y, int r) {
  return (x == y ? 1 : (x == root ? 2 : 2 + (y != root))) <= r;
}

int F(int root, int x, int y, int opy, int r) {
  if (!opy) {
    return F1(root, x, y, r);
  }
  int ans = F1(root, root, y, r);
  if (x != root) ans += F1(root, x, y, r);
  if (y != root) ans += F1(root, y, y, r);
  return ans;
}

void solve2() {
  int root = 0;
  for (int i = 1; i <= n; i++) {
    if (g[i].size() == n - 1) {
      root = i;
    }
  }
  cin >> T;
  for (int x, y, opx, opy, r; T--; ) {
    cin >> x >> y >> opx >> opy >> r;
    if (!opx) {
      cout << F(root, x, y, opy, r);
    } else {
      int ans = F(root, root, y, opy, r);
      if (x != root) ans += F(root, x, y, opy, r);
      if (y != root) ans += F(root, y, y, opy, r);
      cout << ans;
    }
    cout << '\n';
  }
}

int main() {
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
  ios::sync_with_stdio(0), cin.tie(0);
  cin >> subtask >> n;
  for (int i = 1, u, v; i < n; i++) {
    cin >> u >> v;
    g[u].push_back(v), g[v].push_back(u);
  }
  if (subtask == 2) {
    solve();
  } else if (subtask == 1) {
    solve2();
  } else Solution1::Solve();
  return 0;
}

/*
g++ industry.cpp -o industry -O2 -std=c++14 -Wall -Wshadow -Wextra && ./industry < industry.in
*/