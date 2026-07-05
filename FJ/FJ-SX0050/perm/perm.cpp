#include <bits/stdc++.h>

#include "perm.h"

void init(int c, int t) { return; }

std::vector<int> perm(int n) {
  int p = n + 1;
  std::vector<int> vec(n), ans(n, -1);
  std::vector<bool> vis(n);
  std::vector<std::pair<int, int>> req;
  bool fl = false;
  for (int i = 0; i < n; ++i) {
    vec[i] = (fl ? query(0, i - 1) : i == n - 1 ? 0 : query(i + 1, n - 1));
    if (!vec[i]) {
      fl = true;
      p = i;
    }
  }
  for (int i = 0; i < n; ++i)
    if (!i || i == n - 1 || vec[i] != vec[i + (i <= p ? -1 : 1)])
      vis[ans[i] = vec[i]] = true;
    else
      req.emplace_back(vec[i], i);
  std::sort(req.begin(), req.end());
  for (int i = (int)req.size(), j = n - 1; i--;) {
    while (vis[j]) --j;
    ans[req[i].second] = j--;
  }
  return ans;
}
