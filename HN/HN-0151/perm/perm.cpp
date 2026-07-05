#include "perm.h"
#include <bits/stdc++.h>

using namespace std;

const int kMaxN = 3e5 + 5;

int l[kMaxN], r[kMaxN], zrr;

void init(int c, int t) {
  zrr = c;
  return;
}

bool check(int ll, int lr, int rl, int rr, int o) {
  if (o == 0)
    return ll < lr;
  if (o == 1)
    return rl < rr;
  return ll < lr || rl < rr;
}

std::vector<int> perm(int n) {
  vector<int> ans(n);
  if (zrr == 9 || zrr == 10) {
    int now = 1, id = 1;
    ans[0] = 0;
    for (int i = 1; i < n; i++) {
      int v = query(0, i);
      if (v > now) {
        ans[i] = now;
        for (int j = now + 1; j < v; j++) {
          while (ans[id])
            id++;
          ans[id] = j;
          id++;
        }
        now = v;
      }
    }
    return ans;
  } 
  set<int> s;
  for (int i = 0; i < n; i++)
    l[i] = 0, r[i] = n - 1, s.insert(i), ans[i] = 0;
  while (l[0] < r[0]) {
    int m = l[0] + r[0] >> 1;
    int vl = query(l[0], m), vr = query(m + 1, r[0]);
    if (vl) {
      if (l[vl] <= m + 1 && r[0] <= r[vl])
        l[vl] = m + 1, r[vl] = r[0];
    } else {
      if (l[vr] <= m + 1 && r[0] <= r[vr])
        l[vr] = l[0], r[vr] = m;
    }
    for (int i = 1; i < vl; i++)
      l[i] = l[0], r[i] = m;
    for (int i = 1; i < vr; i++)
      l[i] = m + 1, r[i] = r[0];
    l[0] = (vl ? l[0] : m + 1), r[0] = (vl ? m : r[0]);
  }
  ans[l[0]] = 0;
  s.erase(0);
  int L = l[0], R = r[0];
  for (int i = 1; i < n; i++) {
    if (L <= l[i] && r[i] <= R || query(L, R) > i) {
      l[i] = max(l[i], L), r[i] = min(r[i], R);
      continue;
    }
    if (l[i] != r[i]) {
      int ll = (l[i] < L) * l[i], lr = L - 1, rl = R + 1, rr = (r[i] > R ? r[i] : n - 1), o;
      if (r[i] <= R)
        o = 0;
      else if (l[i] >= L)
        o = 1;
      else
        o = 2;
      while (check(ll, lr, rl, rr, o)) {
        int lm = (ll + lr + 1) >> 1, rm = rl + rr >> 1;
        int v = query(lm, rm);
        if (v > i) {
          for (int j = i; j < v; j++) {
            if (r[j] < lm || l[j] > rm)
              continue;
            l[j] = max(l[j], lm), r[j] = min(r[j], rm);
          }
          ll = lm, rr = rm;
        } else
          lr = lm - 1, rl = rm + 1;
      }
      if (o == 0)
        l[i] = r[i] = ll;
      if (o == 1)
        l[i] = r[i] = rr;
      if (o == 2) {
        if (ll == lr && rl == rr) {
          int v = query(ll, rl - 1);
          l[i] = r[i] = (v > i ? ll : rr);
        } else
          l[i] = r[i] = (ll == lr ? ll : rr);
      }
    }
    L = min(L, l[i]), R = max(R, r[i]);
    ans[l[i]] = i;
    s.erase(i);
  }
  for (int i = 0; i < n; i++)
    if (s.find(i) != s.end())
      for (int j = l[i]; j <= r[i]; j++)
        if (!ans[j] && j != l[0]) {
          ans[j] = i;
          break;
        }
  return ans;
}
//cute zrr give me more pts plz