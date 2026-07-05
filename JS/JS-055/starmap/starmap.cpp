#include "starmap.h"
#include <bits/stdc++.h>
#define F(i, a, b) for (int i = (a); i <= (b); ++i)
#define dF(i, a, b) for (int i = (a); i >= (b); --i)
using namespace std;
using i64 = long long;
using uint = unsigned int;
using u64 = unsigned long long;
using vec = vector<int>;
using pii = pair<int, int>;
const int N = 505;

int cid;
void init(int c, int t) {
  cid = c;
}

bool e[N][N];
void starmap(int n, int m, int k, int p, vec u, vec v) {
  F(i, 1, n) F(j, 1, n) e[i][j] = 0;
  F(i, 0, m - 1) e[u[i]][v[i]] = e[v[i]][u[i]] = 1;
  if (5 <= cid && cid <= 7) {
    vector<array<int, 3>> ans;
    F(u, 1, n) {
      while (1) {
        int cnt = 0; F(v, 1, n) cnt += e[u][v];
        if (cnt >= n - 2) break;
        int v = 0, w = 0;
        F(i, 1, n) if (u != i && !e[u][i])
          { if (!v) v = i; else { w = i; break; } }
        ans.push_back({u, v, w});
        e[u][v] = e[v][u] = 1, e[u][w] = e[w][u] = 1;
        e[v][w] ^= 1, e[w][v] ^= 1;
      }
    }
    int tot = 0; F(u, 1, n) F(v, u + 1, n) tot += e[u][v];
    report(tot); for (auto [u, v, w] : ans) invert((vec) {u, v, w});
  }
}