#include <bits/stdc++.h>

using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;

using P = std::pair<std::vector<int>, int>;

int main() {
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int c, n;
  std::cin >> c >> n;

  std::vector<std::vector<int>> adj(n);
  for (int i = 0; i < n - 1; i++) {
    int u, v;
    std::cin >> u >> v;
    u--;
    v--;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  const int logn = std::__lg(n) + 1;
  int cnt = 0;
  std::vector<int> dep(n), dfn(n);
  std::vector<int> p(n, -1);
  std::vector<std::vector<int>> f(n, std::vector<int>(logn));
  auto dfs = [&](auto self, int x) -> void {
    dfn[x] = cnt++;
    f[dfn[x]][0] = p[x];
    for (auto y : adj[x]) {
      if (y == p[x]) {
        continue;
      }
      p[y] = x;
      dep[y] = dep[x] + 1;
      self(self, y);
    }
  };
  dfs(dfs, 0);

  auto cmp = [&](int x, int y) {
    return (x == -1 ? -1 : dfn[x]) < (y == -1 ? -1 : dfn[y]) ? x : y;
  };

  for (int j = 1; j < logn; j++) {
    for (int i = 0; i + (1 << j) - 1 < n; i++) {
      f[i][j] = cmp(f[i][j - 1], f[i + (1 << j - 1)][j - 1]);
    }
  }

  auto lca = [&](int x, int y) {
    if (x == y) {
      return x;
    }
    x = dfn[x];
    y = dfn[y];
    if (x > y) {
      std::swap(x, y);
    }
    x++;
    int k = std::__lg(y - x + 1);
    return cmp(f[x][k], f[y - (1 << k) + 1][k]);
  };

  int x;
  for (int i = 0; i < n; i++) {
    if (adj[i].size() == n - 1) {
      x = i;
    }
  }

  auto get = [&](int s, int t) -> std::vector<int> {
    if (adj[s].size() == n - 1 || adj[t].size() == n - 1) {
      return {s, t};
    } else {
      return {s, x, t};
    }
  };

  auto dis = [&](int s, int t) {
    return dep[s] + dep[t] - dep[lca(s, t)]; 
  };

  int q;
  std::cin >> q;

  std::vector<int> R(n);
  std::vector<int> deg(n);
  std::vector<std::vector<int>> e(n);
  std::vector<std::vector<int>> val(n);

  while (q--) {
    int s, t, ox, oy, r;
    std::cin >> s >> t >> ox >> oy >> r;
    s--;
    t--;

    if (c == 1) {
      std::vector<int> X, Y;
      if (ox == 0) {
        X = {s};
      } else {
        X = get(s, t);
      }
      if (oy == 0) {
        Y = {t};
      } else {
        Y = get(s, t);
      }
      int ans = 0;
      for (auto x : X) {
        for (auto y : Y) {
          int rk;
          if (adj[x].size() == n - 1) {
            rk = x == y ? 1 : 2;
          } else {
            if (x == y) {
              rk = 1;
            } else if (adj[x].size() == n - 1) {
              rk = 2;
            } else {
              rk = 3;
            }
          }
          ans += rk <= r;
        }
      }
      std::cout << ans << "\n";
    } else if (c == 2) {
      if (ox == 1 && oy == 1) {
        std::cout << dis(s, t) << "\n";
      } else if (ox == 0 && oy == 0) {
        std::cout << (s == t) << "\n";
      } else {
        std::cout << 1 << "\n";
      }
    } else {
      int rk = 0;
      for (int i = 0; i < n; i++) {
        e[i].clear();
        val[i].clear();
        deg[i] = 0;
      }
      auto dfs = [&](auto self, int x, int p) -> void {
        for (auto y : adj[x]) {
          if (y == p) {
            continue;
          }
          self(self, y, x);
          e[y].push_back(x);
          deg[x]++;
        }
      };
      dfs(dfs, s, -1);
      std::priority_queue<P, std::vector<P>, std::greater<P>> q;
      for (int i = 0; i < n; i++) {
        if (!deg[i]) {
          q.push({{}, i});
        }
      }
      std::vector<int> lst;
      while (!q.empty()) {
        int x = q.top().second;
        std::vector<int> y = q.top().first;
        q.pop();
        rk += (lst != y);
        R[x] = rk;
        lst = y;
        for (auto j : e[x]) {
          val[j].push_back(R[x]);
          if (--deg[j] == 0) {
            std::sort(val[j].begin(), val[j].end(), std::greater<int>());
            q.push({val[j], j});
          }
        }
      }
      std::cout << (rk - R[t] + 1 <= r) << "\n";
    }
  }

  return 0;
}