#include "perm.h"
#include <bits/stdc++.h>

void init(int c, int t) {
  return;
}
std::vector<int> perm(int n) {
  using namespace std;
  vector<int> smn(n), pmn(n), li(n), ri(n, n - 1);
  int r(n - 1);
  for (; r; --r) {
    smn[r] = query(0, r - 1);
    if (!smn[r]) break;
  }
  int l(0);
  for (; l < r; ++l)
    pmn[l] = query(l + 1, n - 1);
  for (int i(0); i != n; ++i) {
    if (pmn[i]) li[pmn[i] - 1] = max(li[pmn[i] - 1], i + 1);
    if (smn[i]) ri[smn[i] - 1] = min(ri[smn[i] - 1], i - 1);
  }
  for (int i(n - 2); ~i; --i)
    li[i] = max(li[i], li[i + 1]),
    ri[i] = min(ri[i], ri[i + 1]);
  vector<int> ans(n, -1);
  for (int i(0); i != n; ++i) {
    if (!i || pmn[i] != pmn[i - 1]) {
      int x(pmn[i]);
      ans[i] = x;
      li[x] = ri[x] = -1;
    }
    if (i == n - 1 || smn[i] != smn[i + 1]) {
      int x(smn[i]);
      ans[i] = x;
      li[x] = ri[x] = -1;
    }
  }
  for (int x(0); x != n; ++x) {
    if (li[x] == -1) continue;
    while (l >= li[x] && ~ans[l]) --l;
    while (r <= ri[x] && ~ans[r]) ++r;
    if (l >= li[x]) {
      ans[l] = x;
    } else {
      // r <= ri[x] must keep
      ans[r] = x;
    }
  }
  return ans;
}
