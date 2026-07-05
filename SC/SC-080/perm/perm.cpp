#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

int _c;

void init(int _c, int _t) {
  ::_c = _c;
  return;
}

const int N = 3e4;
int n;

struct DSU {
  int fa[N + 1];
  
  void init() {
    for (int i = 0; i < n; i++) {
      fa[i] = i;
    }
    return;
  }
  
  int fd(int x) {
    return x == fa[x] ? x : fa[x] = fd(fa[x]);
  }
} dsu;

void equ(vector<int> &res, int x, int y) {
  res[x] = y;
  dsu.fa[x] = dsu.fd(x + 1);
  return;
}

vector<int> perm(int n) {
  ::n = n;
  vector<int> res(n);
  int l = 0, r = n - 1;
  if (_c == 9 || _c == 10) {
    r = 0;
  }
  else {
    while (l < r) {
      int mid = l + r >> 1;
      if (query(l, mid)) {
        r = mid;
      }
      else {
        l = mid + 1;
      }
    }
  }
  res[l] = 0;
  if (_c == 11 || _c == 12) {
    for (int x = 1; l || r != n - 1;) {
      if (l > n - r - 1) {
        int y = query(0, r);
        if (y == x) {
          res[++r] = x++;
        }
        else {
          while (x < y) {
            res[--l] = x++;
          }
          if (r < n - 1) {
            res[++r] = x++; 
          }
        }
      }
      else {
        int y = query(l, n - 1);
        if (y == x) {
          res[--l] = x++;
        }
        else {
          while (x < y) {
            res[++r] = x++;
          }
          if (l) {
            res[--l] = x++;
          }
        }
      }
    }
    return res;
  }
  dsu.init();
  equ(res, l, 0);
  for (int x = 1; l || r != n - 1;) {
    if (!l || query(0, r) == x) {
      int i = 1, j = 0;
      while (1) {
        int y = query(l, r + j + i);
        if (y != x) {
          if (i == 1) {
            r += j + i;
            equ(res, r, x++);
            while (x < y) {
              assert(dsu.fd(l) < n);
              equ(res, dsu.fd(l), x++);
            }
            break;
          }
          i >>= 1;
        }
        else {
          j += i;
          i <<= 1;
          while (r + j + i >= n) {
            i >>= 1;
          }
        }
      }
    }
    else {
      int i = 1, j = 0;
      while (1) {
        int y = query(l - j - i, r);
        if (y != x) {
          if (i == 1) {
            l -= j + i;
            equ(res, l, x++);
            while (x < y) {
              assert(dsu.fd(l) < n);
              equ(res, dsu.fd(l), x++);
            }
            break;
          }
          i >>= 1;
        }
        else {
          j += i;
          i <<= 1;
          while (l - j - i < 0) {
            i >>= 1;
          }
        }
      }
    }
  }
//  for (int i = 0; i < n; i++) {
//    cout << res[i] << " ";
//  }
//  cout << "\n";
  return res;
}