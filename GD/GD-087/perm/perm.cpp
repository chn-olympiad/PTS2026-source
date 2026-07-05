#include <bits/stdc++.h>
using namespace std;
#ifdef LOCAL
#define debug(...) fprintf(stderr, ##__VA_ARGS__)
#else
#define debug(...) void(0)
#define endl "\n"
#endif
using LL = long long;
#include "perm.h"

void init(int c, int t) {
  return;
}
struct unionset {
  vector<int> fa;
  unionset(int n) : fa(n) { iota(fa.begin(), fa.end(), 0); }
  int find(int x) { return fa[x] == x ? x : fa[x] = find(fa[x]); }
};
std::vector<int> perm(int n) {
  vector<tuple<int, int, int>> rgs;
  rgs.emplace_back(0, n - 1, n);
  {
    int vr = query(0, n - 2), vl = query(1, n - 1), l = 0, r = n - 1;
    while (l < r) {
      int res = -1;
      if (vl > vr) {
        ++l;
        while (l + 1 <= r && (res = query(l + 1, r)) == vl) ++l;
        rgs.emplace_back(l, r, vl);
        vl = res;
      } else {
        --r;
        while (l <= r - 1 && (res = query(l, r - 1)) == vr) --r;
        rgs.emplace_back(l, r, vr);
        vr = res;
      }
    }
  }
  reverse(rgs.begin(), rgs.end());
#ifdef LOCAL
  for (auto [l, r, v] : rgs) debug("[%d, %d] -> %d\n", l, r, v);
#endif
  vector<int> ans(n, -1);
  unionset dsu(n + 1);
  auto setv = [&](int x, int y) {
    assert(ans[x] == -1);
    ans[x] = y;
    dsu.fa[x] = x + 1;
  };
  int lst = 0;
  for (auto [l, r, v] : rgs) {
    assert(lst < v);
    setv(ans[r] == -1 ? r : l, lst++);
    while (lst < v) {
      int x = dsu.find(l);
      assert(x <= r);
      setv(x, lst++);
    }
  }
    for (int i = 0; i < n; i++) debug("%d%c", ans[i], " \n"[i + 1 == n]);
    return ans;
}
