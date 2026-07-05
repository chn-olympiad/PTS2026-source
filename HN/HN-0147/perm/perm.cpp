#include "perm.h"
#include <vector>
#include <iostream>
#include <cstdio>
#include <utility>
#include <set>
#include <map>

using namespace std;

int testId;
map<pair<int, int>, int> f;
set<int> s;

void init(int c, int t) {
  testId = c;
}

int ask(int l, int r) {
  if (f.count(make_pair(l, r))) {
    return f[make_pair(l, r)];
  }
  return f[make_pair(l, r)] = query(l, r);
}

vector<int> perm(int n) {
  int mx = -1, mn = n;
  s.clear();
  f.clear();
  for (int i = 0; i < n; i++) {
    s.insert(i);
  }
  vector<int> ans(n);
  for (int i = 0; i < n - 1; i++) {
    int p = -1;
    if (i == 0) {
      // p[0] = 0
      if (9 <= testId && testId <= 10) {
        p = 0;
        goto finish;
      }
      for (int l = 0, r = n - 1; l <= r; ) {
        int m = (l + r) / 2;
        if (ask(0, m) > 0) {
          p = m;
          r = m - 1;
        } else {
          l = m + 1;
        }
      }
    } else {
      // p 为单调递减+单调递增
      if (11 <= testId && testId <= 12) {
        if (mn > 0 && ask(mn - 1, mx) > i) {
          p = mn - 1;
        } else {
          p = mx + 1;
        }
        goto finish;
      }
      // i 存在于 [mn, mx] 中
      if (mx - mn > 1 && ask(mn, mx) > i) {
        auto x = s.upper_bound(mn);
        ans[*x] = i;
        s.erase(x);
        continue;
      }
      for (int l = mx + 1, r = n - 1; l <= r; ) {
        int m = (l + r) / 2;
        if (ask(mn, m) > i) {
          p = m;
          r = m - 1;
        } else {
          l = m + 1;
        }
      }
      if (p == -1) {
        for (int l = 0, r = mn - 1; l <= r; ) {
          int m = (l + r) / 2;
          if (ask(m, mx) > i) {
            p = m;
            l = m + 1;
          } else {
            r = m - 1;
          }
        }
      }
    }
  finish:
    ans[p] = i;
    s.erase(p);
    mx = max(mx, p);
    mn = min(mn, p);
  }
  ans[*s.begin()] = n - 1;
  return ans;
}