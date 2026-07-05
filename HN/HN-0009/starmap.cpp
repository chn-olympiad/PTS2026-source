#include <bits/stdc++.h>
#define ALL(v) begin(v), end(v)
#define PAR(v, l, r) v.data() + l, v.data() + r
#include "starmap.h"

using u32 = uint32_t;
using i64 = int64_t;
using u64 = uint64_t;

void init(int c, int t) {}
void starmap(int n, int m, int k, int p, std::vector<int> u,
             std::vector<int> v) {
  if (~k & 1) {
    int e = n * (n - 1) / 2;
    if (k % 4 < 2) e -= (e ^ m) & 1;
    return report(e);
  }
  std::queue<int> bfs;
  std::vector<std::set<int>> adj(n);
  auto flip = [&](int u, int v) {
    if (adj[u].count(v))
      adj[u].erase(v), adj[v].erase(u);
    else {
      adj[u].insert(v), adj[v].insert(u);
      if (adj[u].size() >= 2) bfs.push(u);
      if (adj[v].size() >= 2) bfs.push(v);
    }
  };
  for (int i = 0; i < n; ++i)
    for (int j = 0; j < i; ++j) flip(i, j);
  for (int i = 0; i < m; ++i) flip(--u[i], --v[i]);
  std::vector<std::tuple<int, int, int>> op;
  for (int u; bfs.size();) {
    u = bfs.front(), bfs.pop();
    if (adj[u].size() < 2) continue;
    int v = *begin(adj[u]), w = *rbegin(adj[u]);
    flip(u, v), flip(u, w), flip(v, w), op.emplace_back(u, v, w);
  }
  m = 0;
  for (int i = 0; i < n; ++i) m += adj[i].size();
  int ans = n * (n - 1) / 2 - m / 2;
  if (k % 4 == 1 && op.size() % 2) ans -= 1 + 2 * !m;
  report(ans);
  if (k == 3)
    for (auto [u, v, w] : op) invert({++u, ++v, ++w});
}