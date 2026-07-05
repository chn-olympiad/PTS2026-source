#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c, int t) { return; }
vector<int> perm(int n) {
  vector<int> pre(n), suf(n);
  pre[n - 1] = suf[0] = n;
  vector<int> p(n), pos(n);
  pos[0] = n - 1;
  for (int i = 1; i < n; ++i) {
    suf[i] = query(i, n - 1);
    if (suf[i] == 0) { pos[0] = i - 1; break; }
  }
  for (int i = pos[0]; i < n - 1; ++i)
    pre[i] = query(0, i);
  int mnp = pos[0], mxp = pos[0];
  set<int> unu;
  for (int i = 0; i < n; ++i)
    unu.insert(i);
  unu.erase(pos[0]);
  for (int i = 1; i < n; ++i) {
    if (pre[mxp] > i && suf[mnp] > i) {
      pos[i] = *unu.upper_bound(mnp);
    } else if (pre[mxp] > i) {
      while (suf[mnp] == i) --mnp;
      pos[i] = mnp;
    } else {
      while (pre[mxp] == i) ++mxp;
      pos[i] = mxp;
    }
    unu.erase(pos[i]);
  }
  for (int i = 0; i < n; ++i)
    p[pos[i]] = i;
  return p;
}