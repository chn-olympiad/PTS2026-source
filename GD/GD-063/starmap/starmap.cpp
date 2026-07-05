#include "starmap.h"

#include <bits/stdc++.h>
using namespace std;

int c;
void init(int c, int) {
  ::c = c;
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
  if (5 <= c && c <= 7) {
    vector<int> d(n);
    for (auto& x : u) x--;
    for (auto& x : v) x--;
    for (int i = 0; i < m; i++) d[u[i]] ^= 1, d[v[i]] ^= 1;
    int wt = (n - 1) & 1;
    int lose = 0;
    vector<int> s;
    for (int i = 0; i < n; i++)
      if (d[i] != wt) ++lose, s.push_back(i);
    int ans = n * (n - 1) / 2 - lose / 2;
    report(ans);
    vector<vector<int>> g(n, vector<int>(n, 0)), g2(n, vector<int>(n, 1));
    for (int i = 0; i < m; i++) g[u[i]][v[i]] = g[v[i]][u[i]] = 1;
    for (int i = 0; i < lose; i += 2) g2[s[i]][s[i + 1]] = 0;
    for (int i = 1; i < n; i++)
      for (int j = i + 1; j < n; j++)
        if (g[i][j] != g2[i][j]) invert(vector<int>{1, i + 1, j + 1});
  } else {
    if (k & 1) {
      vector<int> d(n);
      for (auto& x : u) x--;
      for (auto& x : v) x--;
      for (int i = 0; i < m; i++) d[u[i]] ^= 1, d[v[i]] ^= 1;
      int wt = (n - 1) & 1;
      int lose = 0;
      vector<int> s;
      for (int i = 0; i < n; i++)
        if (d[i] != wt) ++lose, s.push_back(i);
      int ans = n * (n - 1) / 2 - lose / 2-(k/2)+1;
      report(ans);
    } else {
      int ans = n * (n - 1) / 2;
      report(ans);
    }
  }
}
