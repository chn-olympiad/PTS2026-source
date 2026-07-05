#include "perm.h"

void init(int c, int t) {
  return;
}
std::vector<int> perm(int n) {
  int zero = 0;
  int ll = 0, rr = n - 1;
  while (ll < rr) {
    int mid = (ll + rr) / 2;
    if (query(ll, mid) > 0) rr = mid;
    else ll = mid + 1;
  }
  zero = ll;
  std::vector<int> ans(n);
  std::vector<int> pos;
  int l = zero, r = zero;
  int mex = 1;
  while (l || r < n - 1) {
    if (query(0, r) > mex) {
      int p = l - 1, nmex = 0;
      while (p >= 0) {
        nmex = query(p, r);
        if (nmex > mex) break;
        p--; 
      }
      ans[p] = mex;
      for (int i = p + 1; i < l; i++) {
        pos.push_back(i);
      }
      if (++mex < nmex) for (; mex < nmex; mex++) {
        ans[pos.back()] = mex;
        pos.pop_back();
      }
      l = p;
    } else {
      int p = r + 1, nmex = 0;
      while (p < n) {
        nmex = query(l, p);
        if (nmex > mex) break;
        p++; 
      }
      ans[p] = mex;
      for (int i = p - 1; i > r; i--) {
        pos.push_back(i);
      }
      if (++mex < nmex) for (; mex < nmex; mex++) {
        ans[pos.back()] = mex;
        pos.pop_back();
      }
      r = p;
    }
  }
  return ans;
}
