#include "starmap.h"

void init(int c, int t) {
  return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
  std::vector<int> v) {
  std::vector<std::vector<int>> G(n + 1, std::vector<int>(n + 1));
  for (int i = 0; i < m; i++) {
    G[u[i]][v[i]] = G[v[i]][u[i]] = 1;
  }
  auto change = [&G](int x, int y, int z) {
    G[x][y] ^= 1;
    G[x][z] ^= 1;
    G[y][x] ^= 1;
    G[y][z] ^= 1;
    G[z][x] ^= 1;
    G[z][y] ^= 1;
  };
  std::vector<std::vector<int>> ans;
  for (int i = 1; i <= n; i++) {
    int lst = -1;
    for (int j = 1; j <= n; j++) {
      if (i == j) continue;
      if (G[i][j] == 0) {
        if (lst == -1) {
          lst = j;
        } else {
          ans.push_back({i, lst, j});
          change(i, lst, j);
          lst = -1;
        }
      }
    }
  }
  int res = 0;
  for (int i = 1; i <= n; i++) {
    for (int j = 1; j < i; j++) {
      if (i != j && G[i][j] == 1) res++;
    }
  }
  report(res);
  for (int i = 0; i < ans.size(); i++) invert(ans[i]);
}
