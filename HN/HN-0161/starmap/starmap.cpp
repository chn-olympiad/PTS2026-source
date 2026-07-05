// BLuemoon_
#include <bits/stdc++.h>
#include "starmap.h"

using namespace std;

const int kMaxN = 505;

int cT, T, n, a[kMaxN], g[kMaxN][kMaxN], ans, cnt, f[kMaxN * kMaxN];
vector<int> ret;

void init(int c, int t) { cT = c, T = t; }
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
  fill(g[0], g[kMaxN], 0), ans = cnt = 0;
  for (int i = 0; i < m; i++) {
    g[u[i]][v[i]] = 1, cnt++;
  }
  for (int i = 0; i < 1 << n; i++) {
    if (__builtin_popcount(i) == k) {
      ans = cnt;
      for (int u = 1; u < n; u++) {
        for (int v = u + 1; v <= n; v++) {
          if ((i >> u - 1 & 1) && (i >> v - 1 & 1)) {
            g[u][v] ^= 1, ans += (g[u][v] ? 1 : -1);
          }
        }
      }
      if (ans <= cnt) {
        for (int u = 1; u < n; u++) {
          for (int v = u + 1; v <= n; v++) {
            if ((i >> u - 1 & 1) && (i >> v - 1 & 1)) {
              g[u][v] ^= 1;
            }
          }
        }
      } else {
        cnt = ans, f[++f[0]] = i;
      }
    }
  }
  report(cnt);
  for (int i = 1; i <= f[0]; i++) {
    ret.clear();
    for (int j = 1; j <= n; j++) {
      (f[i] >> j - 1 & 1) && (ret.push_back(j), 0);
    }
    invert(ret);
  }
}
// g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static && ./starmap