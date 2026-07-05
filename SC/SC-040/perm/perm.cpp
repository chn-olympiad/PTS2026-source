#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

int cid, T;

void init(int cid, int T) {
  ::cid = cid;
  ::T = T;
}

vector<int> perm(int n) {
  vector<int> lim(n, -1);
  int pos0 = -1;
  for (int i = 1; i < n; ++i) {
    lim[i - 1] = query(i, n - 1);
    if (lim[i - 1] == 0) {
      pos0 = i - 1;
      break;
    }
  }
  for (int i = n - 2; i >= pos0; --i) {
    lim[i + 1] = query(0, i);
  }
  // for (int i = 0; i < n; ++i) cerr << lim[i] << " \n"[i == n - 1];
  // cerr << "pos0=" << pos0 << endl;
  vector<int> vis(n);
  for (int i = 0; i < n; ++i) vis[lim[i]] = 1;
  int p1 = pos0 - 1, p2 = pos0 + 1;
  vector<int> ans(n, -1);
  ans[0] = lim[0];
  ans[n - 1] = lim[n - 1];
  for (int i = 1; i < pos0; ++i) if (lim[i] != lim[i - 1]) ans[i] = lim[i];
  for (int i = pos0 + 1; i < n; ++i) if (lim[i] != lim[i + 1]) ans[i] = lim[i];
  ans[pos0] = 0;
  // for (int i = 0; i < n; ++i) cerr << ans[i] << " \n"[i == n - 1];
  for (int x = 0; x < n; ++x) if (!vis[x]) {
    while (p1 >= 0 && ~ans[p1]) --p1;
    while (p2 < n && ~ans[p2]) ++p2;
    if (p1 >= 0 && (p2 >= n || lim[p1] < lim[p2]))
      ans[p1] = x, --p1;
    else ans[p2] = x, ++p2;
  }
  return ans;
}