#include <bits/stdc++.h>
using namespace std;
#ifdef LOCAL
#define debug(...) fprintf(stderr, ##__VA_ARGS__)
#else
#define debug(...) void(0)
#define endl "\n"
#endif
using LL = long long;

#include "starmap.h"

void init(int c, int t) {
  return;
}
constexpr int N = 510;
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
  if (k == 2) {
    report(n * (n - 1) / 2);
    bool g[N][N] = {};
    for (int i = 0; i < m; i++) g[u[i]][v[i]] = g[v[i]][u[i]] = true;
    for (int i = 1; i <= n; i++) {
      for (int j = i + 1; j <= n; j++) if (!g[i][j]) invert({i, j});
    }
    return ;
  }
  bool g0[N][N] = {};
  for (int i = 0; i < m; i++) g0[u[i]][v[i]] = g0[v[i]][u[i]] = true;
  if (k == 3) {
    using arr_t = array<int, 3>;
    auto work2 = [&](int t) {
      assert(1 <= t && t <= n);
      int tmp[N] = {};
      for (int i = 1; i <= n; i++) {
        for (int j = i + 1; j <= n; j++) if (i != t && j != t && !g0[i][j]) {
          tmp[i] ^= 1, tmp[j] ^= 1;
        }
      }
      int sz = 0, sz2 = 0;
      for (int i = 1; i <= n; i++) if (i != t) { if (g0[i][t] == tmp[i]) ++sz; else ++sz2; }
      int es = sz / 2 + sz2 + (n - 1) * (n - 2) / 2;
      debug("t = %d, es = %d\n", t, es);
      return make_tuple(es, t);
    };
    auto work = [&](int t, bool construct) {
      assert(1 <= t && t <= n);
      bool g[N][N] = {};
      for (int i = 0; i < m; i++) g[u[i]][v[i]] = g[v[i]][u[i]] = true;
      vector<arr_t> stps;
      auto operate = [&](const arr_t& vec) {
        if (construct) stps.push_back(vec);
        for (int i = 0; i < k; i++) {
          for (int j = 0; j < k; j++) if (i != j) g[vec[i]][vec[j]] ^= 1;
        }
      };
      for (int i = 1; i <= n; i++) {
        for (int j = i + 1; j <= n; j++) if (i != t && j != t && !g[i][j]) {
          operate({i, j, t});
        }
      }
      vector<int> vec;
      for (int i = 1; i <= n; i++) if (i != t && !g[i][t]) vec.push_back(i);
      for (int i = 1; i < (int)vec.size(); i += 2) operate({t, vec[i], vec[i - 1]});
      int es = 0;
      for (int i = 1; i <= n; i++) {
        for (int j = i + 1; j <= n; j++) es += g[i][j];
      }
      return make_tuple(es, t, stps);
    };
    tuple<int, int> ans;
    get<0>(ans) = -1;
    for (int t = 1; t <= 1; t++) {
      auto res = work2(t);
      ans = max(ans, res);
      //  assert(get<1>(ans) == get<1>(res));
    }
    report(get<0>(ans));
    auto fangan = get<2>(work(get<1>(ans), true));
    for (auto v : fangan) invert(vector<int>(v.begin(), v.end()));
    return ;
  }
  if (n > 18) return report(n * (n - 1) / 2), void();
  auto work3 = [&](int S) {
    bool g[20][20] = {};
    for (int i = 0; i < m; i++) g[u[i]][v[i]] = true;
    bool key[20] = {};
    for (int i = 1; i <= n; i++) if (S >> (i - 1) & 1) key[i] = true;
    int cnt = 0, em = 0;
    int ans = 0;
    for (int i = 1; i <= n; i++) {
      for (int j = i + 1; j <= n; j++) {
        if (!key[i] && !key[j]) {
          if (!g[i][j]) g[i][j] ^= 1, cnt += 1;
          ans += 1;
        }
        if (key[i] && key[j]) em += 1;
      }
    }
    vector<pair<int, int>> vec;
    for (int i = 1; i <= n; i++) if (!key[i]) {
      int cnt = 0;
      for (int j = 1; j <= n; j++) if (key[j]) cnt += g[i][j];
      vec.emplace_back(-2 * cnt + k - 2, i);
    }
    sort(vec.rbegin(), vec.rend());
    int i;
    for (i = 1; i < (int)vec.size() && vec[i].first + vec[i - 1].first > 0; i += 2) {
      ans += vec[i - 1].first;
      ans += vec[i].first;
      cnt += 1, ans -= 1;
    }
    int sum = (k - 2) * (k - 3) / 2;
    int ans0 = ans + (cnt & 1 ? sum - em : em);
    if (i < (int)vec.size()) {
      ans += vec[i - 1].first;
      ans += vec[i].first;
      cnt += 1, ans -= 1;
    }
    int ans1 = ans + (cnt & 1 ? sum - em : em);
    return max(ans0, ans1);
  };
  int ans = -1;
  for (int S = 0; S < 1 << n; S++) if (__builtin_popcount(S) == k - 2) ans = max(ans, work3(S));
  report(ans);
}
