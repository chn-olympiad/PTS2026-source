#include <bits/stdc++.h>
#define ALL(v) begin(v), end(v)
#define PAR(v, l, r) v.data() + l, v.data() + r

using u32 = uint32_t;
using i64 = int64_t;
using u64 = uint64_t;

const int N = 1E5 + 5, L = 18;

int c, n, q;
std::array<std::vector<int>, N> adj;

int d;
std::array<int, N> dfn, dep;
std::array<std::array<int, N>, L> lca;
int Min(int u, int v) { return dfn[u] < dfn[v] ? u : v; }
void Dfs(int u, int fa) {
  dep[u] = dep[lca[0][dfn[u] = ++d] = fa] + 1;
  for (int v : adj[u])
    if (v - fa) Dfs(v, u);
}
int Lca(int u, int v) {
  if (u == v) return u;
  auto [l, r] = std::minmax(dfn[u], dfn[v]);
  int k = std::__lg(r - l);
  return Min(lca[k][l + 1], lca[k][r - (1 << k) + 1]);
}
int Dis(int u, int v) { return dep[u] + dep[v] - 2 * dep[Lca(u, v)] + 1; }

std::array<int, N> ord;
std::array<std::vector<int>, N> sub;
std::vector<int> cur;
void Push(int u, int fa) {
  cur.push_back(u);
  for (int v : adj[u])
    if (v - fa) Push(v, u);
}
int Comp(int u, int v) {
  int a = sub[u].size(), b = sub[v].size();
  for (int i = 0; i < std::min(a, b); ++i) {
    int val = Comp(sub[u][i], sub[v][i]);
    if (val) return val;
  }
  return a > b ? -1 : a < b;
}
void Proc(int u, int fa) {
  for (int v : adj[u])
    if (v - fa) Proc(v, u);
  cur.clear();
  for (int v : adj[u])
    if (v - fa) Push(v, u);
  std::sort(ALL(cur), [&](int u, int v) { return Comp(u, v) < 0; });
  int st = 2;
  for (int i = 0; i < cur.size(); ++i) {
    if (i && Comp(cur[i - 1], cur[i])) ++st;
    ord[cur[i]] = st;
  }
  ord[u] = 1, std::swap(cur, sub[u]);
}

int main() {
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  std::cin >> c >> n;
  for (int i = 1, u, v; i < n; ++i)
    std::cin >> u >> v, adj[u].push_back(v), adj[v].push_back(u);

  int root = 0;
  for (int i = 1; i <= n; ++i)
    if (adj[i].size() == n - 1) root = i;

  Dfs(1, 0);
  for (int d = 1; d < L; ++d)
    for (int i = 1; i + (1 << d) - 1 <= n; ++i)
      lca[d][i] = Min(lca[d - 1][i], lca[d - 1][i + (1 << (d - 1))]);

  std::cin >> q;
  for (int s, t, ox, oy, r; q; --q) {
    std::cin >> s >> t >> ox >> oy >> r;
    if (root) {
      std::vector<int> x{s}, y{t};
      if (ox && s - t) {
        x.push_back(t);
        if (s - root && t - root) x.push_back(root);
      }
      if (oy && s - t) {
        y.push_back(s);
        if (s - root && t - root) y.push_back(root);
      }
      int ans = 0;
      auto f = [&](int a, int b) {
        if (a == b) return 1;
        if (b == root) return 2;
        return a == root ? 2 : 3;
      };
      for (int a : x)
        for (int b : y) ans += f(a, b) <= r;
      std::cout << ans << '\n';
      continue;
    }
    if (r == 1) {
      if (ox && oy)
        std::cout << Dis(s, t) << '\n';
      else if (ox || oy)
        std::cout << "1\n";
      else
        std::cout << (s == t) << '\n';
      continue;
    }
    Proc(s, 0);
    std::cout << (ord[t] <= r) << '\n';
  }

  return 0;
}