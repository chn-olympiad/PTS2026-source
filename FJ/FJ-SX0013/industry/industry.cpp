#include <bits/stdc++.h>
#define eb emplace_back
#define sz(x) int((x).size())
#define all(x) (x).begin(), (x).end()

using namespace std;
using LL = long long;
using u64 = unsigned long long;


int tid, n;
const int N = 1e5 + 10, M = 20;
vector<int> g[N];
int dfn[N], st[M][N], dfc, dep[N];

int cmp(int x, int y) {
  return dfn[x] < dfn[y] ? x : y;
}
int lca(int x, int y) {
  if (x == y) {
    return x;
  }
  if ((x = dfn[x]) > (y = dfn[y])) {
    swap(x, y);
  }
  int p = __lg(y - x++);
  return cmp(st[p][x], st[p][y - (1 << p) + 1]);
}
void dfs(int u, int p) {
  st[0][dfn[u] = ++dfc] = p;
  dep[u] = dep[p] + 1;
  for (auto v : g[u]) {
    if (v == p) continue;
    dfs(v, u);
  }
}

namespace Sub1 {
  int rt = 0;
  inline int f(int x, int y) {
    if (x == rt) return 2 - (y == rt);
    if (x == y) return 1;
    if (y == rt) return 2;
    return 3;
  }
  void main() {
    for (int i = 1; i <= n; i++) {
      if (sz(g[i]) == n - 1) {
        rt = i;
      }
    }
    int m;
    cin >> m;
    while (m--) {
      int s, t, x, y, r;
      cin >> s >> t >> x >> y >> r;
      vector<int> X, Y;
      if (x == 0) X = {s};
      else {
        X = {s, rt, t};
      } 
      if (y == 0) {
        Y = {t};
      }
      else {
        Y = {s, rt, t};
      }
      int ans = 0;
      sort(all(X)), X.erase(unique(all(X)), X.end());
      sort(all(Y)), Y.erase(unique(all(Y)), Y.end());
      for (auto x : X) for (auto y : Y) ans += f(x, y) <= r;
      cout << ans << '\n';
    }
  }
}

namespace Sub2 {
  void main() {
    dfs(1, 0);
    for (int j = 1; j < M; j++) {
      for (int i = 1; i <= n - (1 << j) + 1; i++) {
        st[j][i] = cmp(st[j - 1][i], st[j - 1][i + (1 << j - 1)]);
      }
    }
    int m;
    cin >> m;
    while (m--) {
      int s, t, x, y, r;
      cin >> s >> t >> x >> y >> r;
      // clog << 
      if (!x && !y) {
        cout << (s == t) << '\n';
      }
      else if (!x || !y) {
        cout << 1 << '\n';
      }
      else {
        cout << dep[s] + dep[t] - 2 * dep[lca(s, t)] + 1 << '\n';
      }
    }
  }
}

namespace Sub3 {
  const int N = 2010;
  string s[N];
  int f[N][N], ord[N], sz[N], rk[N];
  void dfs(int u, int p) {
    s[u] = "";
    vector<string> vc;
    sz[u] = 1;
    for (auto v : g[u]) {
      if (v == p) continue;
      dfs(v, u);
      sz[u] += sz[v];
      vc.eb(s[v]);
    }
    sort(all(vc), greater<>());
    for (auto t : vc) {
      s[u] += "1";
      s[u] += t;
      s[u] += "0";
      s[u] += "#";
    }
  }
  void main() {
    for (int i = 1; i <= n; i++) {
      dfs(i, 0);
      iota(ord + 1, ord + n + 1, 1);
      sort(ord + 1, ord + n + 1, [&](int x, int y) { return s[x] > s[y]; });
      for (int i = 1; i <= n; i++) {
        rk[ord[i]] = i;
      }
      int cnt = 1;
      f[i][ord[1]] = cnt;
      for (int j = 2; j <= n; j++) {
        f[i][ord[j]] = s[ord[j]] == s[ord[j - 1]] ? f[i][ord[j - 1]] : j;
      }
    }
    int m;
    cin >> m;
    for (int i = 1; i <= m; i++) {
      int s, t, x, y, r;
      cin >> s >> t >> x >> y >> r;
      cout << (f[s][t] <= r) << '\n';
    }
  }
}

namespace FloatingMoon {
  void main() {
    // string A = "0", B = "";
    // clog << (A > B) << "?\n";
    cin >> tid >> n;
    for (int i = 1; i <= n - 1; i++) {
      int u, v;
      cin >> u >> v;
      g[u].eb(v);
      g[v].eb(u);
    }
    if (tid <= 1) {
      Sub1::main();
      return ;
    }
    else if (tid <= 2) {
      Sub2::main();
    }
    else if (tid <= 8) {
      Sub3::main();
    }
  }
}

int main() {
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
  cin.tie(0)->sync_with_stdio(0);
  FloatingMoon::main();
  return 0;
}