#include "starmap.h"
#include <bits/stdc++.h>

using namespace std;
using Pii = pair<int, int>;

mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());

const int N = 505;

void init(int c, int t) {
  return;
}

int fl[N][N], s, hv[N][N], mxs, fd[N][N], p[N];

void F(int x, int y) {
  hv[x][y] ^= 1;
  hv[y][x] ^= 1;
  fl[x][y] ^= 1;
  fl[y][x] ^= 1;
}

void starmap(int n, int m, int k, int _, vector<int> u, vector<int> v) {
  mxs = 0;
  if (k & 1) {
    for (int c = 0; c <= 60; c++) {
      iota(p, p + n + 1, 0);
      shuffle(p + 1, p + n + 1, rnd);
      shuffle(p + 1, p + n + 1, rnd);
      shuffle(p + 1, p + n + 1, rnd);
      for (int i = 0; i < m; i++) {
        hv[p[u[i]]][p[v[i]]] ^= 1;
        hv[p[v[i]]][p[u[i]]] ^= 1;
      }
      for (int p = 0; p <= 5; p++) {
        for (int i = 1; i <= n; i++) {
          int lst = 0;
          for (int j = 1; j <= n; j++) {
            if (!hv[i][j] && j != i) {
              if (lst) {
                int w = i % n + 1;
                if (w == j || w == lst) {
                  w = w % n + 1;
                }
                if (w == j || w == lst) {
                  w = w % n + 1;
                }
                F(i, j);
                F(i, lst);
                F(w, j);
                F(w, lst);
                lst = 0;
              } else {
                lst = j;
              }
            }
          }
        }
        vector<Pii> e;
        for (int i = 1; i <= n; i++) {
          int lst = 0;
          for (int j = 1; j <= n; j++) {
            if (!hv[i][j] && j != i) {
              if (lst) {
                e.push_back({i, lst});
                e.push_back({i, j});
                lst = 0;
              } else {
                lst = j;
              }
            }
          }
        }
        for (int i = 0; i + 3 < e.size(); i += 4) {
          if (!hv[e[i].first][e[i].second] && !hv[e[i + 1].first][e[i + 1].second] && !hv[e[i + 2].first][e[i + 2].second] && !hv[e[i + 3].first][e[i + 3].second]) {
            if (e[i + 2].second != e[i].second && e[i + 3].second != e[i + 1].second) {
              F(e[i + 2].second, e[i].second);
              F(e[i + 3].second, e[i + 1].second);
              F(e[i].first, e[i].second);
              F(e[i + 1].first, e[i + 1].second);
              F(e[i + 2].first, e[i + 2].second);
              F(e[i + 3].first, e[i + 3].second);
            } else if (e[i + 2].second != e[i + 1].second && e[i + 3].second != e[i].second) {
              F(e[i + 2].second, e[i + 1].second);
              F(e[i + 3].second, e[i].second);
              F(e[i].first, e[i].second);
              F(e[i + 1].first, e[i + 1].second);
              F(e[i + 2].first, e[i + 2].second);
              F(e[i + 3].first, e[i + 3].second);
            }
          }
        }
        if (k == 3) {
          for (int i = 1; i <= n; i++) {
            int lst = 0;
            for (int j = 1; j <= n; j++) {
              if (!hv[i][j] && j != i) {
                if (lst) {
                  F(i, lst);
                  F(i, j);
                  F(lst, j);
                  lst = 0;
                } else {
                  lst = j;
                }
              }
            }
          }
        }
      }
      s = 0;
      for (int i = 1; i <= n; i++) {
        for (int j = i + 1; j <= n; j++) {
          s += hv[i][j];
        }
      }
      if (s > mxs) {
        mxs = s;
        for (int i = 1; i <= n; i++) {
          for (int j = 1; j <= n; j++) {
            fd[p[i]][p[j]] = fl[i][j];
          }
        }
      }
      for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
          fl[i][j] = hv[i][j] = 0;
        }
      }
    }
    report(mxs);
  } else if (!(k & 1) && k != 2) {
    s = n * (n - 1) / 2;
    report(s - ((m & 1) != (s & 1)));
  } else {
    for (int i = 0; i < m; i++) {
      hv[u[i]][v[i]] ^= 1;
      hv[v[i]][u[i]] ^= 1;
    }
    report(n * (n - 1) / 2);
    for (int i = 1; i <= n; i++) {
      for (int j = i + 1; j <= n; j++) {
        if (!hv[i][j]) {
          invert({i, j});
        }
      }
    }
  }
  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= n; j++) {
      fd[i][j] = fl[i][j] = hv[i][j] = 0;
    }
  }
}
/*
g++ grader.cpp starmap.cpp -o starmap -std=c++14 -O2 && ./starmap
 */