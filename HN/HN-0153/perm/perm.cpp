#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N = 3e4 + 5;
int c, n;
unordered_map<int, int> a[N];
void init(int x, int t) { c = x; }
int Q(int l, int r) {
  return a[l].count(r) ? a[l][r] : (a[l][r] = query(l, r));
}
int C0() {
  int l = -1, r = n;
  for (int o; l + 1 < r;) {
    Q(0, o = l + r >> 1) ? r = o : l = o;
  }
  return r;
}
vector<int> perm(int m) {
  n = m;
  for (int i = 0; i < n; i++) a[i].clear();
  if (c >= 1 && c <= 3) {
    vector<int> p(n, 0);
    iota(p.begin(), p.end(), 0);
    int x = C0();
    do {
      bool g = 1;
      for (int i = 0; i <= x && g; i++) {
        vector<int> f(n + 1, 0);
        for (int j = i, v = 0; j < n && g; j++) {
          for (f[p[j]] = 1; f[v]; v++);
          j >= x && (g &= v == Q(i, j));
        }
      }
      if (g) return p;
    } while(next_permutation(p.begin(), p.end()));
  } else if (c >= 9 && c <= 10) {
    vector<pair<int, int>> h;
    h.push_back({0, 0});
    set<int> s;
    for (int i = 1, v = 1; i < n; i++) {
      int x = Q(0, i);
      x != v && (h.push_back({i, x - 1}), v = x), s.insert(i);
    }
    vector<int> p(n, 0);
    for (int i = 1; i < h.size(); i++) {
      for (int j = h[i - 1].second + 1; j <= h[i].second; j++) {
        int k = *--s.upper_bound(h[i].first);
        p[k] = j, s.erase(k);
      }
    }
    return p;
  } else if (c >= 11 && c <= 12) {
    vector<int> p(n, 0);
    int x = C0();
    for (int i = x, j = x, k = 1; k < n; k++) {
      if (!i) p[++j] = k;
      else if (j == n - 1) p[--i] = k;
      else {
        p[Q(i - 1, j) == k + 1 ? --i : ++j] = k;
      }
    }
    return p;
  }
  vector<int> p(n, 0);
  int x = C0();
  set<int> s;
  for (int i = 0; i < n; i++) i != x && (s.insert(i), 1);
  int i = x, j = x, k = 1;
  for (; (i || j < n - 1) && k < n && s.size();) {
    if (Q(0, j) > k) {
      int l = -1, r = i;
      for (int o; l + 1 < r;) {
        Q(o = l + r >> 1, j) > k ? l = o : r = o;
      }
      l = max(l, 0), i = l;
      for (int y; k < Q(l, j); k++) {
        y = *s.lower_bound(l), p[y] = k, s.erase(y);
      }
    } else {
      int l = i, r = n;
      for (int o; l + 1 < r;) {
        Q(i, o = l + r >> 1) > k ? r = o : l = o;
      }
      r = min(r, n - 1), j = r;
      for (int y; k < Q(i, r); k++) {
        y = *--s.upper_bound(r), p[y] = k, s.erase(y);
      }
    }
  }
  for (int x : s) p[x] = k++;
  return p;
}
// cutezrr