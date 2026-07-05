#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
constexpr int N = 509;
bitset<N> mp[N];
void init(int c, int t) {

}
int calc(int n, const vector<int> &vec) {
  int res = 0;
  for (int i = 0; i < vec.size(); ++i)
    for (int j = i + 1; j < vec.size(); ++j) {
      res -= mp[vec[i]][vec[j]], res += !mp[vec[i]][vec[j]];
      mp[vec[i]][vec[j]] = mp[vec[i]][vec[j]] ^ 1;
      mp[vec[j]][vec[i]] = mp[vec[j]][vec[i]] ^ 1;
    }
  return res;
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
  for (int i = 1; i <= n; ++i) for (int j = 1; j <= n; ++j) mp[i][j] = 0;
  for (int i = 1; i <= n; ++i) mp[i][i] = 1;
  for (int i = 0; i < m; ++i) mp[u[i]][v[i]] = mp[v[i]][u[i]] = 1;
  int w = m;
  vector<vector<int>> q;
  if (k == 3) {
    for (int i = 1; i <= p; ++i) {
      int nw = w;
      for (int j = 1; j <= n; ++j) {
        for (int k = j + 1; k <= n; ++k) {
          if (!mp[j][k]) {
            auto res = mp[j] & mp[k];
            int t = 0;
            for (int l = 1; l <= n && !t; ++l)
              if (l != j && l != k && res[l] == 0) t = l;
            if (!t) continue;
            w += calc(n, {j, k, t});
            q.push_back({j, k, t});
          }
        }
      }
      if (nw == w) break;
    }
  }
  else {
    for (int i = 1; i <= p; ++i) {
      int nw = w, mx = 0;
      vector<int> tmp;
      for (int j = 0; j < 1 << n; ++j) {
        if (__builtin_popcount(j) != k) continue;
        vector<int> vec;
        for (int l = 0; l < n; ++l)
          if (j >> l & 1) vec.push_back(l + 1);
        int t = calc(n, vec);
        if (t > 0) {
          q.push_back(vec);
          w += t;
        }
        else calc(n, vec);
      }
      if (w == nw) break;
    }
    // cerr << w << '\n';
    w = n * (n - 1) / 2;
  }
  report(w);
  for (auto i : q) {
    invert(i);
  }
}