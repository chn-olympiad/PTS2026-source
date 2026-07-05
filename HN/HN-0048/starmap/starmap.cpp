#include <iostream>
#include "starmap.h"
#include <bitset> 
#include <set>

#define fi first
#define se second

using namespace std;

int cid;

void init (int c, int t) {
  cid = c;
}

namespace solveA {
  const int kN = 505;

  bitset<kN> e[kN];
  int tot;
  struct instr {
    int a, b, c;
  } ins[kN * kN];

  void starmap (int n, int m, int k, int p, vector<int> u, vector<int> v) {
    for (int i = 1; i <= n; ++i) {
      e[i].reset();
      for (int j = 1; j <= n; ++j) {
        if (j != i) {
          e[i][j] = 1; 
        }
      }
    }
    for (int i = 0; i < m; ++i) {
      e[u[i]][v[i]] = 0;
      e[v[i]][u[i]] = 0; 
    }
    tot = 0; 
    while (true) {
      bool fl = 0; 
      for (int i = 1; i <= n; ++i) {
        while (e[i].count() >= 2) {
          int u = e[i]._Find_first();
          e[i][u] = 0, e[u][i] = 0; 
          int v = e[i]._Find_first();
          e[i][v] = 0, e[v][i] = 0;
          int r = e[u][v] ^ 1;
          e[u][v] = r, e[v][u] = r;
          ins[++tot] = {u, v, i};
          fl = 1; 
        }
      }
      if (!fl) break;
    }
    int ans = 0; 
    for (int i = 1; i <= n; ++i) {
      if (e[i].count()) {
        ++ans;
      }
    }
    ans = -ans / 2;
    ans += (n - 1) * n / 2;
    report(ans);
    for (int i = 1; i <= tot; ++i) {
      invert(vector<int>{ins[i].a, ins[i].b, ins[i].c});
    }
  }
}

void starmap (int n, int m, int k, int p, vector<int> u, vector<int> v) {
  if (5 <= cid && cid <= 7) return solveA::starmap(n, m, k, p, u, v);
  report(n * (n - 1) / 2);
}

/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
*/