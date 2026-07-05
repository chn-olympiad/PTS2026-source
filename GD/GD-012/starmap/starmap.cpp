#include "starmap.h"
#include <bits/stdc++.h>

int TASKID;

void init(int c, int t) {
  TASKID = c;
  return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
  using namespace std;
  if (k == 3 || (TASKID >= 5 && TASKID <= 7)) {
    vector<vector<bool>> gra(n, vector<bool>(n, true));
    for (int i(0); i != m; ++i) {
      --u[i], --v[i];
      gra[u[i]][v[i]] = gra[v[i]][u[i]] = false;
    }
    vector<int> mat(n, -1);
    vector<vector<int>> ops;
    auto flip = [&](int x, int y) {
      gra[x][y] = gra[y][x] = !gra[x][y];
    };
    for (int i(0); i != n; ++i) {
      for (int j(0); j != i; ++j) {
        if (!gra[i][j]) continue;
        int k(mat[j]);
        if (~k) {
//        assert(gra[j][k]);
          ops.push_back({i + 1, j + 1, k + 1});
          flip(i, j), flip(j, k), flip(i, k);
          mat[j] = mat[k] = -1;
        }
      }
      int &c(mat[i] = -1);
      for (int j(0); j != i; ++j) {
        if (!gra[i][j]) continue;
        if (~c) {
          ops.push_back({i + 1, j + 1, c + 1});
          flip(i, j), flip(j, c), flip(i, c);
          mat[j] = c, mat[c] = j;
          c = -1;
        } else c = j, mat[c] = i;
      }
    }
    int ans(0);
    for (int i(0); i != n; ++i)
      if (~mat[i]) ++ans;
    report(n * (n - 1) / 2 - ans / 2);
    for (const auto& op : ops) invert(op);
  } else if (n <= 7 || (TASKID >= 1 && TASKID <= 2)) {
    vector<vector<int>> id(n, vector<int>(n));
    int a(n * (n - 1) / 2);
    for (int i(0), c(0); i != n; ++i)
      for (int j(0); j != i; ++j) id[i][j] = id[j][i] = c++;
    int st(0);
    for (int i(0); i != m; ++i)
      --u[i], --v[i], st ^= 1 << id[u[i]][v[i]];
    vector<int> pre(1 << a, -1), prs(1 << a);
    pre[st] = -2;
    for (int s(0); s != (1 << n); ++s) {
      if (__builtin_popcount(s) != k) continue;
      int se(0);
      for (int i(0); i != n; ++i)
        if ((s >> i) & 1)
          for (int j(0); j != i; ++j)
            if ((s >> j) & 1) se ^= 1 << id[i][j];
      for (int x(0); x != (1 << a); ++x) {
        if (pre[x] == -1) continue;
        if (~pre[x ^ se]) continue;
        pre[x ^ se] = s;
        prs[x ^ se] = x;
      }
    }
    int t(0);
    for (int s(0); s != (1 << a); ++s)
      if (~pre[s] && __builtin_popcount(s) > __builtin_popcount(t)) t = s;
//  assert(~pre[t]);
    report(__builtin_popcount(t));
    while (pre[t] != -2) {
      vector<int> iv;
      for (int i(0); i != n; ++i)
        if ((pre[t] >> i) & 1) iv.push_back(i + 1);
      invert(iv);
      t = prs[t];
    }
  }
}
