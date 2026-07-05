#include "perm.h"
#include <bits/stdc++.h>

using namespace std;

int o;

vector<int> perm(int n) {
  vector<int> p(n);
  for (int i = 0; i < n; i++) {
    p[i] = -1;
  }
  if (o == 9 || o == 10) {
    p[0] = 0;
    for (int i = 1, v = 1; i < n; i++) {
      int _v = query(0, i);
      if (v != _v) {
        for (int j = i; j >= i - (_v - v) + 1; j--) {
          p[j] = v + i - j;
        }
        v = _v;
      }
    }
    set<int> s;
    for (int i = 0; i < n; i++) {
      s.insert(i);
    }
    for (int i = 0; i < n; i++) {
      if (p[i] != -1) {
        s.erase(p[i]);
      }
    }
    for (int i = 0; i < n; i++) {
      if (p[i] == -1) {
        p[i] = *s.begin();
        s.erase(p[i]);
      }
    }
  } else if (o == 11 || o == 12) {
    int v = n, i, j;
    for (i = 0; i < n - 1; i++) {
      int _v = query(i + 1, n - 1);
      if (_v != v) {
        p[i] = _v;
        v = _v;
      } else {
        break;
      }
    }
    v = n;
    for (j = n - 1; j > i; j--) {
      int _v = query(0, j - 1);
      if (_v != v) {
        p[j] = _v;
        v = _v;
      } else {
        break;
      }
    }
    set<int> s;
    for (int i = 0; i < n; i++) {
      s.insert(i);
    }
    for (int i = 0; i < n; i++) {
      if (p[i] != -1) {
        s.erase(p[i]);
      }
    }
    for (int i = 0; i < n; i++) {
      if (p[i] == -1) {
        p[i] = *s.begin();
        s.erase(p[i]);
      }
    }
    // for (int i = 0; i < n; i++) {
    //   cout << p[i] << " ";
    // }
    // cout << "\n";
  } else {
    int l = -1, r = n;
    for (; l + 1 < r;) {
      int m = l + r >> 1;
      query(l + 1, m) ? (r = m) : (l = m);
    }
    p[r] = 0;
    l = r;
    for (int i = 1; i < n; i++) {
      if (query(l, r) > i) {
        for (int j = l; j <= r; j++) {
          if (p[j] == -1) {
            p[j] = i;
            break;
          }
        }
      } else if (l && query(0, r) > i) {
        int L = -1, R = l;
        for (; L + 1 < R;) {
          int m = L + R >> 1;
          (query(m, r) > i) ? (L = m) : (R = m);
        }
        p[L] = i;
        l = L;
      } else {
        int L = r, R = n;
        for (; L + 1 < R;) {
          int m = L + R >> 1;
          (query(l, m) > i) ? (R = m) : (L = m);
        }
        p[R] = i;
        r = R;
      }
    }
    // for (int i = 0; i < n; i++) {
    //   cout << p[i] << " ";
    // }
    // cout << "\n";
  }
  return p;
}

void init(int c, int t) {
  o = c;
  return ;
}