#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;


int sub_id;

void init(int c, int t) {
  sub_id = c;
}

constexpr int N = 505;

bitset<N> a[N];

int cnt_deg[N], tot_deg[N];

mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());

void starmap(int n, int m, int k, int p, vector<int> gu, vector<int> gv) {
  for (int i = 1; i <= n; ++i) {
    a[i].reset();
    tot_deg[i] = cnt_deg[i] = 0;
  }

  auto add_edge = [&](int u, int v) -> void {
    a[u][v] = a[v][u] = true;
    ++tot_deg[u], ++tot_deg[v];
  };

  auto del_edge = [&](int u, int v) -> void {
    a[u][v] = a[v][u] = false;
    --tot_deg[u], --tot_deg[v];
  };

  auto change_edge = [&](int u, int v) -> void {
    if (a[u][v]) {
      del_edge(u, v);
    } else {
      add_edge(u, v);
    }
  };

  for (int i = 0; i < m; ++i) {
    add_edge(gu[i], gv[i]);
  }


  vector<vector<int>> real_ans;
  if (k == 2) {
    for (int i = 1; i <= n; ++i) {
      for (int j = i + 1; j <= n; ++j) {
        if (!a[i][j]) {
          real_ans.push_back({i, j});
          change_edge(i, j);
        }
      }
    }
  } else if (k == 3) {
    while (true) {
      bool flag = false;
      for (int i = 1; i <= n; ++i) {
        for (int j = i + 1; j <= n; ++j) {
          for (int k = j + 1; k <= n; ++k) {
            int sum = a[i][j] + a[j][k] + a[k][i];
            if (sum <= 1) {
              real_ans.push_back({i, j, k});
              change_edge(i, j);
              change_edge(j, k);
              change_edge(i, k);
              flag = true;
            }
          }
        }
      }
      if (!flag) break;
    }
  } else {
    vector<int> for_id(n), use_v;
    iota(for_id.begin(), for_id.end(), 1);

    for (int x = 0; x < 1; ++x) {
      shuffle(for_id.begin(), for_id.end(), rnd);
      use_v.resize(k);
      for (int i = 0; i < k; ++i) use_v[i] = for_id[i];
      for (int i = 0; i < k; ++i) {
        for (int j = i + 1; j < k; ++j) {
          change_edge(use_v[i], use_v[j]);
        }
      }
      real_ans.push_back(use_v);
    }

    int T = 1500 / n;
    while (T--) {
      shuffle(for_id.begin(), for_id.end(), rnd);
      int op = 0;
      use_v.resize(k - 2);
      for (int i = 0; i < k - 2; ++i) use_v[i] = for_id[i];
      while (true) {
        bool flag = false;
        for (int ii = k - 2; ii < n; ++ii) {
          int i = for_id[ii];
          for (int jj = ii + 1; jj < n; ++jj) {
            int j = for_id[jj];
            for (int kk = jj + 1; kk < n; ++kk) {
              int k = for_id[kk];
              int sum = a[i][j] + a[j][k] + a[k][i];
              if (sum <= 1) {
                op ^= 1;
                change_edge(i, j);
                change_edge(j, k);
                change_edge(i, k);
                use_v.push_back(i), use_v.push_back(j);
                real_ans.push_back(use_v);
                use_v.pop_back(), use_v.pop_back();
                use_v.push_back(j), use_v.push_back(k);
                real_ans.push_back(use_v);
                use_v.pop_back(), use_v.pop_back();
                use_v.push_back(k), use_v.push_back(i);
                real_ans.push_back(use_v);
                use_v.pop_back(), use_v.pop_back();
                flag = true;
              }
            }
          }
        }
        if (!flag) break;
      }
      if (op) {
        int mn = 4;
        auto res = make_tuple(0, 0, 0);
        for (int ii = k - 2; ii < n; ++ii) {
          int i = for_id[ii];
          for (int jj = ii + 1; jj < n; ++jj) {
            int j = for_id[jj];
            for (int kk = jj + 1; kk < n; ++kk) {
              int k = for_id[kk];
              int sum = a[i][j] + a[j][k] + a[k][i];
              if (sum < mn) {
                mn = sum, res = make_tuple(i, j, k);
              }
            }
          }
        }
        auto [i, j, k] = res;
        change_edge(i, j);
        change_edge(j, k);
        change_edge(i, k);
        use_v.push_back(i), use_v.push_back(j);
        real_ans.push_back(use_v);
        use_v.pop_back(), use_v.pop_back();
        use_v.push_back(j), use_v.push_back(k);
        real_ans.push_back(use_v);
        use_v.pop_back(), use_v.pop_back();
        use_v.push_back(k), use_v.push_back(i);
        real_ans.push_back(use_v);
        use_v.pop_back(), use_v.pop_back();
      }
    }  
  }

  int report_ans = 0;
  for (int i = 1; i <= n; ++i) {
    for (int j = i + 1; j <= n; ++j) {
      report_ans += a[i][j];
    } 
  }
  report(report_ans);
  int cnttt = 0;
  for (auto& x : real_ans) {
    if (++cnttt > p) break;
    invert(x);
  }
}