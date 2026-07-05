/*
My English is very bad. Hope you can understand.

Ahhhhh! My pen is broken.

WTF? Two jiaohu problem?

g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
./perm
*/
#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;

int __Case, __T;
map<pii, int> mp;

void init(int _Case, int _T) {
  __Case = _Case, __T = _T;
}

int Get(int l, int r) {
  if(mp.count({l, r})) {
    return mp[{l, r}];
  }
  return mp[{l, r}] = query(l, r);
}

vector<int> perm(int n) {
  mp.clear();
  vector<int> v(n, -1);
  int l, r;
  if(__Case == 9 || __Case == 10) {
    l = r = v[0] = 0;
  }else {
    int L = 0, R = n;
    for(; L < R; ) {
      int mid = (L + R) >> 1;
      (Get(0, mid) > 0 ? R = mid : L = mid + 1);
    }
    l = r = L, v[L] = 0;
  }
  for(int i = 1; i < n; ) {
    if(r == n - 1 || (l > 0 && Get(0, r) > i)) {
      int j = l - 1;
      for(; j > 0 && Get(j, r) <= i; --j) {
      }
      for(int p = j; i < Get(j, r); ++i) {
        for(; v[p] != -1; ++p) {
        }
        v[p] = i;
      }
      l = j;
    }else {
      int j = r + 1;
      for(; j < n - 1 && Get(l, j) <= i; ++j) {
      }
      for(int p = j; i < Get(l, j); ++i) {
        for(; v[p] != -1; --p) {
        }
        v[p] = i;
      }
      r = j;
    }
  }
  return v;
}
