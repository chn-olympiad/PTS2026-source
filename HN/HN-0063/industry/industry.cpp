#include <bits/stdc++.h>
#define int long long

using namespace std;

const int N = 200005;

vector<int> g[N];
int dep[N], fat[N][20];
int cnt1[N], cnt2[N];

void dfs(int u, int fa) {
  fat[u][0] = fa;
  for (int i = 1; i < 20; i++) {
    fat[u][i] = fat[fat[u][i - 1]][i - 1];
  }
  dep[u] = dep[fa] + 1;
  for (int v : g[u]) {
    if (v != fa) {
      dfs(v, u);
    }
  }
}

int lca(int u, int v) {
  if (dep[u] > dep[v]) {
    swap(u, v);
  }
  for (int i = 19; ~i; i--) {
    if (dep[fat[v][i]] >= dep[u]) {
      v = fat[v][i];
    }
  }
  if (u == v) {
    return u;
  }
  for (int i = 19; ~i; i--) {
    if (fat[u][i] != fat[v][i]) {
      u = fat[u][i], v = fat[v][i];
    }
  }
  return fat[u][0];
}

int dis(int u, int v) {
  return dep[u] + dep[v] - 2 * dep[lca(u, v)];
}

signed main() {
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
  ios::sync_with_stdio(0);
  cin.tie(0), cout.tie(0);
  int c, n;
  cin >> c >> n;
  for (int i = 1; i < n; i++) {
    int u, v;
    cin >> u >> v;
    g[u].push_back(v);
    g[v].push_back(u);
  }
  int m;
  cin >> m;
  while (m--) {
    int s, t, ox, oy, r;
    cin >> s >> t >> ox >> oy >> r;
    int sx = ox ? dis(s, t) : 1, sy = oy ? dis(s, t) : 1;
    cout << floor(1.0 * sx * sy * r / n + 0.5) << '\n';
  }
}