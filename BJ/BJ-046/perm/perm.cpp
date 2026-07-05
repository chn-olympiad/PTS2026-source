#include "perm.h"

#include <bits/stdc++.h>
using namespace std;

void init(int c, int t) {
  return;
}
std::vector<int> perm(int n) {
  vector<int> suf(n, 0), pre(n, 0);
  suf[0] = pre[n - 1] = n;
  
  int pos = 0;
  for (int i = 1; i < n; i++) {
    suf[i] = query(i, n - 1);
    if (!suf[i]) break;
    pos = i;
  }
  for (int i = n - 2; i >= pos; i--) pre[i] = query(0, i);

  // cerr << "pos 0 is " << pos << "\n";
  // cerr << "suf qry ";
  // for (int i = 0; i < n; i++) cerr << suf[i] << " ";
  // cerr << "\n";
  // cerr << "pre qry ";
  // for (int i = 0; i < n; i++) cerr << pre[i] << " ";
  // cerr << "\n";

  vector<int> ans(n, 0);
  int l = pos, r = pos;
  set<int> S;
  for (int i = 1; i < n; i++) {
    // cerr << "start finding " << i << "\n";
    if (suf[l] > i && pre[r] > i) {
      ans[*S.begin()] = i;
      S.erase(S.begin());
      // cerr << "  inside\n";
    } else if (suf[l] > i) {
      int pt = r + 1;
      while (pre[pt] <= i) S.emplace(pt), pt++;
      ans[pt] = i;
      r = pt;
      // cerr << "  right " << pt << "\n";
    } else if (pre[r] > i) {
      int pt = l - 1;
      while (suf[pt] <= i) S.emplace(pt), pt--;
      ans[pt] = i;
      l = pt;
      // cerr << "  left " << pt << "\n";
    }
  }
  return ans;
}
