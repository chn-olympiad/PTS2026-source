#include "perm.h"
#include <bits/stdc++.h>

using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;

void init(int c, int t) {
  return;
}

std::vector<int> perm(int n) {
  std::vector<int> p(n);
  std::vector<int> L(n), R(n);
  L[0] = n;
  int l = n - 1, r = n - 1;
  for (int i = 1; i < n; i++) {
    L[i] = query(i, n - 1);
    if (L[i] == 0) {
      l = r = i - 1;
      break;
    }
  }
  for (int i = r; i < n - 1; i++) {
    R[i] = query(0, i);
  }
  R[n - 1] = n;
  std::set<int> s;
  for (int i = 0; i < n; i++) {
    s.insert(i);
  }
  s.erase(l);
  int mex = 1;
  while (l != 0 || r != n - 1) {
    if (l == 0 || L[l] > mex) {
      while (r < n) {
        r++;
        int c = std::min(L[l], R[r]);
        if (c > mex) {
          int i = r;
          while (c > mex) {
            i = *--s.upper_bound(i);
            p[i] = mex;
            s.erase(i);
            mex++;
          }
          break;
        }
      }
    } else {
      while (l > 0) {
        l--;
        int c = std::min(R[r], L[l]);
        if (c > mex) {
          int i = l;
          while (c > mex) {
            i = *s.lower_bound(i);
            p[i] = mex;
            s.erase(i);
            mex++;
          }
          break;
        }
      }
    }
  }
  return p;
}