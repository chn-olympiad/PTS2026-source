#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int cnt;
map<pair<int, int>, int> mp;
map<tuple<int, int, int>, int> prem, sucm;
void init(int c, int t) {

}
vector<int> perm(int n) {
// #define assert(x) (666 + (x))
  // cerr << ++cnt << '\n';
  mp.clear(), prem.clear(), sucm.clear();
  vector<int> ans(n, -1), rem(n, 0);
  auto print = [&](const auto &vec) -> void {
    cerr << "\n--------start---------\n";
    for (int i = 0; i < n; ++i) cerr << vec[i] << ' ';
    cerr << "\n---------end----------\n";
  };
  auto Q = [&](int l, int r) -> int {
    // assert(l <= r);
    if (mp.count({l, r})) return mp[{l, r}];
    return mp[{l, r}] = query(l, r);
  };
  auto setp = [&](int p, int x) -> bool {
    if (!rem[x]) return rem[x] = 1, ans[p] = x, true;
    return false;
  };
  auto asg = [&](int l, int r, int pl, int pr) -> bool {
    int yes = 0, p = l;
    for (int i = pl; i <= pr; ++i) {
      if (rem[i]) continue;
      rem[i] = 1;
      while (p <= r && ans[p] != -1) ++p;
      ans[p] = i, yes = true;
      // assert(p <= r);
    }
    return yes;
  };
  auto pre = [&](int lft, int rht, int lst) -> int {
    if (prem.count({lft, rht, lst})) return -1;
    int l = -1, r = lft - 1;
    while (l < r) {
      int m = (l + r + 1) >> 1;
      if (Q(m, rht) > lst) l = m;
      else r = m - 1;
    }
    return prem[{lft, rht, lst}] = l;
  };
  auto suc = [&](int lft, int rht, int lst) -> int {
    if (sucm.count({lft, rht, lst})) return n;
    int l = rht + 1, r = n;
    while (l < r) {
      int m = (l + r) >> 1;
      if (Q(lft, m) > lst) r = m;
      else l = m + 1;
    }
    return sucm[{lft, rht, lst}] = l;
  };
  int l = 0, r = n - 1, one = 0, zero = 0;
  while (l < r) {
    int m = (l + r) >> 1;
    if (Q(0, m) > 0) r = m;
    else l = m + 1;
  }
  zero = l;
  // cerr << one << ' ' << zero << '\n';
  l = zero + 1, r = n - 1;
  while (l < r) {
    int m = (l + r) >> 1;
    if (Q(zero, m) > 1) r = m;
    else l = m + 1;
  }
  if (l < n && Q(zero, l) > 1) one = l;
  else {
    l = 0, r = zero - 1;
    while (l < r) {
      int m = (l + r + 1) >> 1;
      if (Q(m, zero) > 1) l = m;
      else r = m - 1;
    }
    one = l;
  }
  setp(one, 1), setp(zero, 0);
  int L = zero, R = one;
  if (L > R) swap(L, R);
  asg(L, R, 2, Q(L, R) - 1);
  bool ok = true;
  vector<int> lft = {L}, rht = {R};
  while (ok) {
    ok = false;
    while (R + 1 < n && ans[R + 1] != -1) ++R;
    while (L > 0 && ans[L - 1] != -1) --L;
    vector<int> tl, tr;
    for (int i : lft)
      if (i <= L) tl.push_back(i);
    for (int i : rht)
      if (R <= i) tr.push_back(i);
    tl.swap(lft), tr.swap(rht);
    for (int L : lft) {
      for (int lst = Q(L, R), i = R + 1; i < n; i = suc(L, i, lst)) {
        int m = Q(L, i);
        if (m != lst) {
          int now = 0;
          now |= setp(i, lst);
          now |= asg(L, i, lst + 1, m - 1);
          if (now) rht.push_back(i);
          lst = m, ok |= now;
        }
      }
    }
    for (int R : rht) {
      for (int lst = Q(L, R), i = L - 1; i >= 0; i = pre(i, R, lst)) {
        int m = Q(i, R);
        if (m != lst) {
          int now = 0;
          now |= setp(i, lst);
          now |= asg(i, R, lst + 1, m - 1);
          if (now) lft.push_back(i);
          lst = m, ok |= now;
        }
      }
    }
  }
  int p = 0;
  for (int i = 0; i < n; ++i) {
    if (ans[i] == -1) {
      while (p < n && rem[p]) ++p;
      ans[i] = p;
      // assert(p < n);
    }
  }
// #undef assert
  // print(ans);
  return ans;
}