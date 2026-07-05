// BLuemoon_
#include <bits/stdc++.h>
#include "perm.h"

using namespace std;

const int kMaxN = 3e4 + 5, kMaxM = 105;

int cT, T, c[kMaxN], L, R, cur;
map<int, int> mp;
set<int> s;
vector<int> ret;

int Calc(int x, int y, int n) { return x * n + y; }
void init(int c, int t) { cT = c, T = t; }
vector<int> perm(int n) {
  fill(c, c + n, -1), mp.clear();
  L = 0, R = n - 1;
  for (int mid = L + R >> 1; L < R; mid = L + R >> 1) {
    !mp.count(Calc(L, mid, n)) && (mp[Calc(L, mid, n)] = query(L, mid));
    mp[Calc(L, mid, n)] == 0 ? L = mid + 1 : R = mid;
  }
  s.clear(), c[L] = 0;
  for (int i = 0; i < n; i++) {
    i != L && (s.insert(i), 0);
  }
  for (int i = 1; i < n; i++) {
    int pos;
    !mp.count(Calc(L, R, n)) && (mp[Calc(L, R, n)] = query(L, R));
    if (mp[Calc(L, R, n)] > i) {
      pos = *s.lower_bound(L);
    } else {
      !mp.count(Calc(0, R, n)) && (mp[Calc(0, R, n)] = query(0, R));
      if (mp[Calc(0, R, n)] != i) {
        int l = 0, r = L - 1;
        for (int mid = l + r >> 1; l < r; mid = l + r >> 1) {
          !mp.count(Calc(mid + 1, R, n)) && (mp[Calc(mid + 1, R, n)] = query(mid + 1, R));
          mp[Calc(mid + 1, R, n)] != i ? l = mid + 1 : r = mid;
        }
        L = pos = l;
      } else {
        int l = R + 1, r = n - 1;
        for (int mid = l + r >> 1; l < r; mid = l + r >> 1) {
          !mp.count(Calc(L, mid, n)) && (mp[Calc(L, mid, n)] = query(L, mid));
          mp[Calc(L, mid, n)] == i ? l = mid + 1 : r = mid;
        }
        R = pos = l;
      }
    }
    c[pos] = i, s.erase(pos);
  }
  ret.clear();
  for (int i = 0; i < n; i++) {
    ret.push_back(c[i]);
  }
  return ret;
}
// g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static && ./perm