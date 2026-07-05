// g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static && ./perm
#include "perm.h"
#include <bits/stdc++.h>

const int kMaxN = 3e4 + 5;

void init(int c, int t) {
  return;
}
std::vector<int> perm(int n) {
  static int pre[kMaxN], suf[kMaxN];
  static int pl[kMaxN], pr[kMaxN];
  static int df1[kMaxN], df2[kMaxN];
  static std::vector<int> vec[kMaxN];
  std::fill_n(pre, n, -1);
  std::fill_n(suf, n, -1);
  std::fill_n(df1, n, 1e9);
  std::fill_n(df2, n, -1e9);
  std::vector<int> res(n, -1);
  for (int i = 0; i < n; ++i) vec[i].clear();
  suf[0] = pre[n - 1] = n;
  for (int i = 0; i < n; ++i) pl[i] = 0, pr[i] = n - 1;
  for (int l = 1, r = n - 2;; ++l, --r) {
    suf[l] = query(l, n - 1);
    if (suf[l] == 0) { pl[0] = pr[0] = l - 1; break; }
    pre[r] = query(0, r);
    if (pre[r] == 0) { pl[0] = pr[0] = r + 1; break; }
  }
  for (int i = 1; i < n - 1; ++i) {
    if (i <= pl[0] && suf[i] == -1) suf[i] = query(i, n - 1);
    if (i >= pl[0] && pre[i] == -1) pre[i] = query(0, i);
  }
  for (int i = 0; i < n; ++i) {
    if (pre[i] != -1) {
      // for (int j = 0; j < pre[i]; ++j) pr[j] = std::min(pr[j], i);
      if (pre[i]) df1[pre[i] - 1] = std::min(df1[pre[i] - 1], i);
      if (pre[i] != n) pl[pre[i]] = std::max(pl[pre[i]], i + 1);
    }
    if (suf[i] != -1) {
      // for (int j = 0; j < suf[i]; ++j) pl[j] = std::max(pl[j], i);
      if (suf[i]) df2[suf[i] - 1] = std::max(df2[suf[i] - 1], i);
      if (suf[i] != n) pr[suf[i]] = std::min(pr[suf[i]], i - 1);
    }
  }
  for (int i = n - 1; ~i; --i) {
    if (i < n - 1) df1[i] = std::min(df1[i], df1[i + 1]);
    if (i < n - 1) df2[i] = std::max(df2[i], df2[i + 1]);
    pl[i] = std::max(pl[i], df2[i]), pr[i] = std::min(pr[i], df1[i]);
  }
  for (int i = 0; i < n; ++i) {
    assert(pl[i] <= pr[i]);
    vec[pr[i]].emplace_back(i);
  }
  std::set<int> st;
  for (int i = 0; i < n; ++i) {
    st.emplace(i);
    for (auto j : vec[i]) {
      auto it = st.lower_bound(pl[j]);
      assert(it != st.end());
      res[*it] = j, st.erase(it);
    }
  }
  return res;
}
