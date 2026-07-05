#include "starmap.h"
#include <bits/stdc++.h>

using namespace std;

void init(int c, int t) {
  return;
}


void starmap(int n, int m, int k, int p, vector<int> u,
    vector<int> v) {
  vector<vector<bool>> g(n + 1, vector<bool>(n + 1));
  for (int i = 0; i < m; i++) {
    g[u[i]][v[i]] = g[v[i]][u[i]] = 1;
  }
  if (k == 2) {
    report(n * (n - 1) / 2);
    for (int i = 1; i <= n; i++) for (int j = i + 1; j <= n; j++)
      if (!g[i][j]) invert((vector<int>){i, j});
    return;
  }

  map<vector<vector<bool>>, vector<vector<int>>> mp;
  pair<int, vector<vector<int>>> ans;
  auto calc = [&](vector<vector<bool>> &st) {
    int cnt = 0;
    for (int i = 1; i <= n; i++)
      for (int j = i + 1; j <= n; j++)
        cnt += st[i][j];
    return cnt;
  };
  vector<vector<int>> s;
  function<void(int, vector<vector<bool>>)> dfs = [&](int step, vector<vector<bool>> st) {
    mp[st] = s;
    int val = calc(st);
    if (val < ans.first) return;
    ans = {val, mp[st]};
    if (!step) return;
    for (int i = 0; i < (1 << n); i++) if (__builtin_popcount(i) == k) {
      vector<int> vec;
      for (int j = 0; j < n; j++) if (i >> j & 1)
        vec.push_back(j + 1);

      auto nst = st;
      for (int u : vec) for (int v : vec)
        nst[u][v] = !nst[u][v];
      s.push_back(vec);
      if (!mp.count(nst)) dfs(step - 1, nst);
      s.pop_back();
    }
  }; dfs(p, g);

  report(ans.first);
  for (auto x : ans.second) invert(x);
}