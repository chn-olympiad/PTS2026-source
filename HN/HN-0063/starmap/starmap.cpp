#include "starmap.h"
#include <bits/stdc++.h>

using namespace std;

namespace AmaoFox {
const int N = 505;
bool e[N][N], on[N][N];
void flip(vector<int> p) {
  for (int x = 0; x < p.size(); x++) {
    for (int y = x + 1; y < p.size(); y++) {
      if (!e[p[x]][p[y]]) {
        e[p[x]][p[y]] = e[p[y]][p[x]] = 1;
      } else {
        e[p[x]][p[y]] = e[p[y]][p[x]] = 0;
      }
    }
  }
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= n; j++) {
      e[i][j] = on[i][j] = 0;
    }
  }
  for (int i = 0; i < m; i++) {
    e[u[i]][v[i]] = e[v[i]][u[i]] = 1;
  }
  if (k == 2) {
    report(n * (n - 1) / 2);
    for (int i = 1; i <= n; i++) {
      for (int j = i + 1; j <= n; j++) {
        if (!e[i][j]) {
          invert(vector<int>{i, j});
        }
      }
    }
    return;
  }
  vector<vector<int>> ans;
  if (k == 3) {
    for (int i = 1; i < n; i++) {
      for (int j = i + 1; j < n; j++) {
        if (!e[i][j]) {
          flip(vector<int>{i, j, n});
          ans.push_back({i, j, n});
        }
      }
    }
    for (int i = 1; i < n; i++) {
      for (int j = i + 1; j < n; j++) {
        if (!e[i][n] && !e[j][n]) {
          flip(vector<int>{i, j, n});
          ans.push_back({i, j, n});
        }
      }
    }
    int sum = 0;
    for (int i = 1; i <= n; i++) {
      for (int j = i + 1; j <= n; j++) {
        sum += e[i][j];
      }
    }
    report(sum);
    for (auto i : ans) {
      invert(i);
    }
    return;
  }
  for (int i = 1; i <= 4; i++) {
    for (int j = i + 1; j <= 4; j++) {
      if (!e[i][j]) {
        vector<int> p = {i, j};
        for (int l = n - k + 3; l <= n; l++) {
          p.push_back(l);
        }
        flip(p);
        ans.push_back(p);
      }
    }
  }
  for (int i = 5; i <= k + 1; i++) {
    int cnt = 0;
    for (int j = 1; j < i; j++) {
      cnt += e[j][i];
    }
    if (i % 2) {
      while (cnt != i - 1) {
        vector<int> p;
        int j = 1;
        while ((cnt % 2 ? !e[j][i] : e[j][i])) {
          j++;
        }
        for (int l = 1; l < i; l++) {
          if (l != j) {
            p.push_back(l);
          }
        }
        for (int j = i + 1; j <= k + 1; j++) {
          p.push_back(j);
        }
        while (p.size() >= k) {
          p.pop_back();
        }
        p.push_back(i);
        flip(p);
        ans.push_back(p);
        p.pop_back();
        p.push_back(n);
        flip(p);
        ans.push_back(p);
        cnt = (cnt % 2 ? i - cnt : i - 2 - cnt);
      }
    } else {
      if (cnt % 2 == 0) {
        vector<int> p;
        for (int j = 1; j <= k; j++) {
          if (j != i) {
            p.push_back(j);
          }
        }
        while (p.size() >= k) {
          p.pop_back();
        }
        p.push_back(i);
        flip(p);
        ans.push_back(p);
        cnt = (i - 1) - cnt;
        p.pop_back();
        p.push_back(n);
        flip(p);
        ans.push_back(p);
      }
      while (cnt != i - 1) {
        int j = 1;
        while (cnt < i / 2 ? !e[j][i] : e[i][j]) {
          j++;
        }
        vector<int> p;
        for (int l = 1; l < i; l++) {
          if (l != j) {
            p.push_back(l);
          }
        }
        for (int l = i + 1; l <= k + 1; l++) {
          p.push_back(l);
        }
        while (p.size() >= k) {
          p.pop_back();
        }
        p.push_back(i);
        flip(p);
        ans.push_back(p);
        cnt = (cnt < i / 2 ? i - cnt : i - 2 - cnt);
        p.pop_back();
        p.push_back(n);
        flip(p);
        ans.push_back(p);
      }
    }
  }
  for (int i = k + 2; i < n; i++) {
    vector<int> hard;
    for (int j = 1; j < i; j++) {
      if (!e[j][i]) {
        hard.push_back(j);
      }
    }
    while (hard.size() >= k - 1) {
      vector<int> p;
      for (int j = 1; j < k; j++) {
        p.push_back(hard.back());
        hard.pop_back();
      }
      p.push_back(i);
      flip(p);
      ans.push_back(p);
      p.pop_back();
      p.push_back(n);
      flip(p);
      ans.push_back(p);
    }
  }
  int sum = 0;
  for (int i = 1; i <= n; i++) {
    for (int j = i + 1; j <= n; j++) {
      sum += e[i][j];
    }
  }
  report(sum);
  for (auto i : ans) {
    invert(i);
  }
  return;
}
} // namespace AmaoFox

void init(int c, int t) {
  return;
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
  AmaoFox::starmap(n, m, k, p, u, v);
}
