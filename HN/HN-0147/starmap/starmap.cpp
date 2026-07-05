#include "starmap.h"
#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

const int kMaxN = 505;

int id[kMaxN], best[kMaxN], e[kMaxN][kMaxN], n, mx, lst;
vector<vector<int>> ans;

void init(int c, int t) {

}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
  for (int i = 1; i <= n; i++) {
    fill(e[i] + 1, e[i] + n + 1, 0);
  }

  auto calc = [&]() {
    int cnt = 0;
    for (int i = 1; i <= n; i++) {
      for (int j = i + 1; j <= n; j++) {
        cnt += e[i][j];
      }
    }
    return cnt;
  };

  auto check = [&]() {
    for (int i = 1; i <= k; i++) {
      for (int j = i + 1; j <= k; j++) {
        e[id[i]][id[j]] ^= 1;
      }
    }
    int val = calc();
    if (val > mx) {
      mx = val;
      copy(id + 1, id + k + 1, best + 1);
    }
    for (int i = 1; i <= k; i++) {
      for (int j = i + 1; j <= k; j++) {
        e[id[i]][id[j]] ^= 1;
      }
    }
  };

  auto dfs = [&](auto &&self, int x) {
    if (x > k) {
      check();
      return;
    }
    for (int i = id[x - 1] + 1; i <= n; i++) {
      id[x] = i;
      self(self, x + 1);
    }
  };
  calc();

  for (int i = 0; i < m; i++) {
    e[u[i]][v[i]] = e[v[i]][u[i]] = 1;
  }
  mx = calc();
  ans.clear();
  while (p--) {
    lst = mx;
    dfs(dfs, 1);
    if (mx == lst) {
      break;
    }
    for (int i = 1; i <= k; i++) {
      for (int j = i + 1; j <= k; j++) {
        e[best[i]][best[j]] ^= 1;
      }
    }
    ans.emplace_back();
    for (int i = 1; i <= k; i++) {
      ans.back().push_back(best[i]);
    }
  }
  report(mx);
  for (auto &i : ans) {
    invert(i);
  }
}