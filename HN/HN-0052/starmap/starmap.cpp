// g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static && ./starmap
#include "starmap.h"
#include <bits/stdc++.h>

const int kMaxN = 705;

int cid;

void init(int c, int t) {
  cid = c;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
  static int st[1 << 8];
  static int id[10][10];
  static short ff[1 << 28];
  static short pre[1 << 28];
  static std::bitset<(1 << 28)> vis;
  vis.reset();
  if (cid == 1 || cid == 2) {
    int cnt = 0;
    for (int i = 1; i <= n; ++i)
      for (int j = i + 1; j <= n; ++j)
        id[i][j] = cnt++;
    int now = 0;
    for (int i = 0; i < m; ++i) now |= (1 << id[u[i]][v[i]]);
    std::vector<int> vs;
    int lim = cnt;
    if ((k * (k - 1) / 2) % 2 == 0) {
      int c = __builtin_popcount(now);
      if (c % 2 != lim % 2) --lim;
    }
    for (int s = 0; s < (1 << n); ++s) {
      st[s] = 0;
      for (int i = 1; i <= n; ++i)
        for (int j = i + 1; j <= n; ++j)
          if ((s >> (i - 1) & 1) && (s >> (j - 1) & 1))
            st[s] |= (1 << id[i][j]);
      if (__builtin_popcount(s) == k) vs.emplace_back(s);
    }
    int res = now, ct = __builtin_popcount(now);
    std::queue<int> q;
    // std::function<void(int)> dfs = [&] (int s) {
    //   if (ct == cnt) return;
    //   vis[s] = 1;
    //   if (__builtin_popcount(s) > ct) {
    //     res = s, ct = __builtin_popcount(s);
    //   }
    //   for (auto i : vs) {
    //     int t = s ^ st[i];
    //     if (vis[t]) continue;
    //     vis[t] = 1, pre[t] = i, dfs(t);
    //   }
    // };
    // dfs(now);
    q.emplace(now), vis[now] = 1, ff[now] = 0;
    for (; !q.empty();) {
      if (ct == lim) break;
      int s = q.front(); q.pop();
      if (ff[s] > p) break;
      if (__builtin_popcount(s) > ct) {
        res = s, ct = __builtin_popcount(s);
      }
      for (auto i : vs) {
        int t = s ^ st[i];
        if (vis[t]) continue;
        vis[t] = 1, ff[t] = ff[s] + 1, pre[t] = i, q.emplace(t);
      }
    }
    std::vector<int> vec;
    for (int i = res; i != now; i ^= st[pre[i]]) vec.emplace_back(pre[i]);
    std::reverse(vec.begin(), vec.end());
    std::cerr << ct << '\n';
    report(ct);
    for (auto s : vec) {
      std::vector<int> v;
      for (int i = 1; i <= n; ++i)
        if (s >> (i - 1) & 1)
          v.emplace_back(i);
      invert(v);
    }
  }
}
