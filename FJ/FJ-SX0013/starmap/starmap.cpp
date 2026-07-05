#include "starmap.h"
#include <bits/stdc++.h>
#define eb emplace_back
#define sz(x) int((x).size())
#define all(x) (x).begin(), (x).end()


using namespace std;

void init(int c, int t) {
    return;
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
  vector<int> st(n);
  for (int i = 0; i < m; i++) {
    st[u[i] - 1] |= 1 << (v[i] - 1);
    st[v[i] - 1] |= 1 << (u[i] - 1);
  }
  vector<int> opt;
  for (int i = 0; i < (1 << n); i++) {
    if (__builtin_popcount(i) != k) continue;
    opt.eb(i);
  }
  vector<int> S;
  int tot = k * (k - 1) / 2;
  while (true) {
    int flag = 0;
    int me = 1e9, mx = 0;
    for (auto x : opt) {
      int e = 0;
      for (int i = 0; i < n; i++) {
        if (x >> i & 1)
          e += __builtin_popcount(st[i] & x);
      }
      e /= 2;
      if (e < me) {
        me = e, mx = x;
      }
      // if (e < tot - e) {
      //   S.eb(x);
      //   flag = 1;
      //   for (int i = 0; i < n; i++) if (x >> i & 1) st[i] ^= x ^ (1 << i);
      //   break;
      // }
    }
    if (me < tot - me) {
      S.eb(mx);
      flag = 1;
      for (int i = 0; i < n; i++) if (mx >> i & 1) st[i] ^= mx ^ (1 << i);
    }
    if (flag == 0) break; 
  }
  int ans = 0;
  for (int i = 0; i < n; i++) ans += __builtin_popcount(st[i]);
  report(ans / 2);
  for (auto x : S) {
    vector<int> vc;
    for (int i = 0; i < n; i++) if (x >> i & 1) vc.eb(i + 1);
    invert(vc);
  }
}

/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static && echo OK && time ./starmap
*/