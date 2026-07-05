#include "perm.h"
#include<bits/stdc++.h>
#define rep(i,l,r) for (int i = l; i <= r; i ++)
#define rrp(i,l,r) for (int i = l; i >= r; i --)
using namespace std;
const int N = 3e4 + 5;

void init(int c, int t) {
  return;
}

vector<int> perm(int n) {
  auto qry = [&](int l, int r) {
    if (l > r) return 0;
    if (l == 1 && r == n) return n;
    return query(l - 1, r - 1);
  };
  vector<int> F(n + 1);
  int pos = 0;
  rep (i, 1, n + 1) {
    int t = qry(i, n);
    if (t) {
      F[i] = t;
    } else {
      pos = i - 1; break;
    }
  }
  rep (i, pos + 1, n) F[i] = qry(1, i);
  int Fk = qry(1, pos);
  int l = pos, r = pos, x = 1;
  vector<int> unmatch, ans(n + 1, 0);
  while (x < n) {
    int fl = F[l], fr = F[r];
    if (r == pos) fr = Fk;
    // cerr << "myout " << l << ' ' << r << ' ' << fl << ' ' << fr << '\n';
    if (fl > x) {
      int i = r + 1;
      while (i < n && F[i] == x) ++ i;
      // assert(F[i] > x);
      ans[i] = x;
      rep (j, r + 1, i - 1) 
        unmatch.push_back(j);
      int val = min(F[i], fl);
      // cerr << i << ' ' << x + 1 << ' ' << val << '\n';
      rep (j, x + 1, val - 1) {
        // if (unmatch.empty()) {
        //   return {};
        // }
        // assert(unmatch.size());
        ans[unmatch.back()] = j;
        unmatch.pop_back();
      }
      x = val, r = i;
    } else {
      int i = l - 1;
      while (i > 1 && F[i] == x) -- i;
      // assert(F[i] > x);
      ans[i] = x;
      rep (j, i + 1, l - 1) 
        unmatch.push_back(j);
      int val = min(F[i], fr);
      // cerr << i << ' ' << x + 1 << ' ' << val << '\n';
      rep (j, x + 1, val - 1) {
        // if (unmatch.empty()) {
        //   return {};
        // }
        // assert(unmatch.size());
        ans[unmatch.back()] = j;
        unmatch.pop_back();
      }
      x = val, l = i;
    } 
  }
  // cerr << "mother fucker\n";
  // assert(unmatch.empty());
  // assert(x == n);
  vector<int> p(n, 0);
  rep (i, 1, n) p[i - 1] = ans[i];
  return p;
}
