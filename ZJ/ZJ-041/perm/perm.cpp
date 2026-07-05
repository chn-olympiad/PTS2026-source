#include"perm.h"
#include<bits/stdc++.h>
void init(int cc, int T) {}
std :: vector<int> perm(int n) {
  std :: vector<int> a(n);
  std :: iota(a.begin(), a.end(), 0);
  std :: set<int> s(a.begin(), a.end());
  std :: fill(a.begin(), a.end(), -1);
  auto qry = [&](int l, int r) -> int {
    if(l > r) return 0;
    if(r - l + 1 == n) return n;
    return query(l, r);
  };
  for(int i = 0, t = 1, lst = -1; i < n; i++) {
    int r = t ? qry(i + 1, n - 1)
              : qry(0, i);
    if(r != lst) {
      if(t) s.erase(lst = a[i] = r);
      else s.erase(a[i] = lst), lst = r;
    }
    if(r == 0)
      t = 0, lst = qry(0, i);
  }
  auto cv = [&](int&x, auto it) {
    x = *it, s.erase(it);
  };
  for(int i = 0; i < n && a[i] != 0; i++)
    if(a[i] == -1)
      cv(a[i], s.upper_bound(a[i - 1]));
  for(int i = n - 1; i >= 0; i--)
    if(a[i] == -1)
      cv(a[i], std :: prev(s.end()));
  return a;
}