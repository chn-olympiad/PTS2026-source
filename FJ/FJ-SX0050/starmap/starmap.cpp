#include <bits/stdc++.h>

#include "starmap.h"

namespace Farewell {

constexpr int N = 5e3 + 5;

using Vi = std::vector<int>;

int c, T;
bool g[N][N];

namespace K2 {

void solve(int n) {
  report(n * (n - 1) / 2);
  for (int u = 1; u <= n; ++u)
    for (int v = u + 1; v <= n; ++v)
      if (!g[u][v]) invert({u, v});
}

}

namespace K3 {

void solve(int n) {
  // WDF
}

}

void clear(int n) {
  for (int i = 1; i <= n; ++i) std::fill(g[i] + 1, g[i] + n + 1, false);
}

void starmap_impl(int n, int m, int k, int p, Vi &u, Vi &v) {
  clear(n);
  for (int i = 0; i < m; ++i) g[u[i]][v[i]] = g[v[i]][u[i]] = true;
  if (k == 2) return K2::solve(n);
  if (k == 3) return K3::solve(n);
}

}  // namespace Farewell.

void init(int c, int t) {
  Farewell::c = c;
  Farewell::T = t;
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
  std::vector<int> v) { Farewell::starmap_impl(n, m, k, p, u, v); }
