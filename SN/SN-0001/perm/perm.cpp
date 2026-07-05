#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<int, int>;

void init(int task, int tests) {}
int _n;
map<pii, int> his;
int Q(int l, int r) {
  if (l == 1 && r == _n) return _n;
  l--, r--;
  auto it = his.find({l, r});
  if (it != his.end()) return it->second;
  // cerr << l << " " << r << "?\n";
  return his[{l, r}] = query(l, r);
}

vector<int> perm(int n) {
  his.clear(), _n = n;
  // int l0 = 1, r0 = n, p = -1;
  // while (l0 <= r0) {
  //   int mid = l0 + r0 >> 1;
  //   if (Q(mid, n)) p = mid, l0 = mid + 1;
  //   else r0 = mid - 1;
  // }
  int p = n;
  for (int i = 2; i <= n; i++) {
    if (Q(i, n) == 0) {
      p = i - 1; break;
    }
  }
  vector<int> res(n, -1); res[p - 1] = 0;
  vector<bool> vis(n, false); vis[0] = true;
  vector<int> inv(n, -1); inv[0] = p - 1;
  for (int i = p - 1, c = Q(p, n); i >= 1; i--) {
    int nc = Q(i, n);
    if (c != nc) res[i - 1] = c, vis[c] = true, inv[c] = i - 1;
    c = nc;
  }
  for (int i = p + 1, c = Q(1, p); i <= n; i++) {
    int nc = Q(1, i);
    if (c != nc) res[i - 1] = c, vis[c] = true, inv[c] = i - 1;
    c = nc;
  }
  set<int> S;
  for (int i = 0; i < n; i++) {
    if (res[i] == -1) {
      S.insert(i);
    }
  }
  for (int i = 0, L = n, R = 0; i < n; i++) {
    if (!vis[i]) {
      auto it = S.lower_bound(L);
      assert(it != S.end());
      int k = *it;
      assert(k <= R);
      res[k] = i, vis[i] = true, inv[i] = k;
      S.erase(k);
      // for (int k = L; k <= R; k++) {
      //   if (res[k] == -1) {
      //     res[k] = i;
      //     vis[i] = true;
      //     inv[i] = k;
      //     break;
      //   }
      // }
    }
    L = min(L, inv[i]), R = max(R, inv[i]);
  }
  return res;
}
// g++ -o T perm.cpp grader.cpp -O2 -std=c++14 -fsanitize=undefined,address