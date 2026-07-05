#include <bits/stdc++.h>

using u32 = unsigned; constexpr u32 N{100001};

u32 c, n, q; std::vector<u32> tr[N];

namespace A
{
  u32 c;
  inline bool chk(u32 x, u32 y, u32 r)
  { u32 f; if (x == c) { if (y == c) { f = 1; } else { f = 2; } } else { if (y == x) { f = 1; } else if (y == c) { f = 2; } else { f = 3; } } return f <= r; }
  inline void solve(void)
  {
    for (u32 i{1}; i <= n; i++) { if (tr[i].size() > 1) { c = i; break; } }
    for (u32 s, t, x, y, r; q; q--)
    {
      std::cin >> s >> t >> x >> y >> r; std::vector<u32> p{s}, X, Y; u32 k{0}; if (t != s) { p.emplace_back(t); } if (s != c && t != c) { p.emplace_back(c); }
      if (x) { X = p; } else { X = {s}; } if (y) { Y = p; } else { Y = {t}; } for (u32 u : X) { for (u32 v : Y) { k += chk(u, v, r); } } std::cout << k << '\n';
    }
  }
}

namespace r1
{
  u32 d[N], fa[N];
  void dfs(u32 u) { for (u32 v : tr[u]) { if (v != fa[u]) { fa[v] = u; d[v] = d[u] + 1; dfs(v); } } }
  inline void solve(void)
  {
    dfs(1);
    for (u32 s, t, x, y, r; q; q--)
    {
      std::cin >> s >> t >> x >> y >> r; if (!x && !y) { std::cout << (s == t) << '\n'; continue; } if (!(x & y)) { std::cout << "1\n"; continue; } u32 l{1};
      if (d[t] > d[s]) { std::swap(s, t); } while (d[s] > d[t]) { s = fa[s]; l++; } while (s != t) { s = fa[s]; t = fa[t]; l += 2; } std::cout << l << '\n';
    }
  }
}

namespace r2
{
  u32 p[2], d[2][N], fa[2][N];
  std::pair<u32, u32> find(u32 u, u32 p, u32 d)
  { std::pair<u32, u32> x{u, d}; for (u32 v : tr[u]) { if (v != p) { auto y{find(v, u, d + 1)}; if (y.second > x.second) { x = y; } } } return x; }
  void dfs(u32 u, u32 t) { for (u32 v : tr[u]) { if (v != fa[t][u]) { fa[t][v] = u; d[t][v] = d[t][u] + 1; dfs(v, t); } } }
  inline void solve(void)
  {
    p[0] = find(1, 0, 0).first; p[1] = find(p[0], 0, 0).first; dfs(p[0], 0); dfs(p[1], 1);
    for (u32 s, t, c, x, y, r; q; q--) { std::cin >> s >> t >> x >> y >> r; c = (d[0][s] < d[1][s]); std::cout << (t == fa[c][s]) << '\n'; }
  }
}

namespace o0
{
  inline void solve(void)
  {
    for (u32 s, t, x, y, r; q; q--)
    {
      std::cin >> s >> t >> x >> y >> r;
    }
  }
}

signed main(void)
{
  freopen("industry.in", "r", stdin); freopen("industry.out", "w", stdout); std::cin.tie(nullptr) -> sync_with_stdio(false);
  std::cin >> c >> n; for (u32 i{1}, u, v; i < n; i++) { std::cin >> u >> v; tr[u].emplace_back(v); tr[v].emplace_back(u); } std::cin >> q;
  if (c == 1) { A::solve(); } else if (c == 2) { r1::solve(); } else if (c <= 4) { r2::solve(); } else if (c <= 6) { o0::solve(); }
}
