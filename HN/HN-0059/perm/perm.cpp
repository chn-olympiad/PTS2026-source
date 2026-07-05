#include "perm.h"
#include <bits/stdc++.h>

using namespace std;

const int N = 3e4 + 5;

void init(int c, int t) {
}

int fa[N];

int F(int x) {
  return fa[x] == x ? x : fa[x] = F(fa[x]);
}

vector<int> perm(int n) {
  vector<int> pre = {n}, suf = {n}, ans(n, -1), lt(n, -1), rt(n, -1);
  for (int i = n - 2, v; i >= 0 && (v = query(0, i)); i--) {
    pre.push_back(v);
  }
  reverse(pre.begin(), pre.end());
  for (int i = 1, v; i + pre.size() <= n; i++) {
    suf.push_back(query(i, n - 1));
  }
  reverse(suf.begin(), suf.end());
  for (int i = suf.size(), j = 1; i < n; i++, j++) {
    if (pre[j] != pre[j - 1]) {
      ans[i] = pre[j - 1];
      for (int k = pre[j - 1] + 1; k < pre[j]; k++) {
        rt[k] = i - 1;
      }
    }
  }
  ans[suf.size() - 1] = 0;
  for (int i = suf.size() - 1, j = 1; i--; j++) {
    if (suf[j - 1] != suf[j]) {
      ans[i] = suf[j - 1];
      for (int k = suf[j - 1] + 1; k < suf[j]; k++) {
        lt[k] = i + 1;
      }
    }
  }
  for (int k = 1; k < suf[0]; k++) {
    lt[k] = suf.size() - 1;
  }
  for (int k = 1; k < pre[0]; k++) {
    rt[k] = suf.size() - 1;
  }
  for (int i = 0; i <= n; i++) {
    fa[i] = i;
  }
  for (int i = 0; i < n; i++) {
    if (ans[i] != -1) {
      fa[i] = i + 1;
    }
  }
  for (int i = 0; i < n; i++) {
    if (lt[i] != -1 && rt[i] != -1) {
      int p = F(lt[i]);
      ans[p] = i;
      fa[p] = p + 1;
    }
  }
  return ans;
}
/*
g++ grader.cpp perm.cpp -o perm -std=c++14 -O2 && ./perm
 */