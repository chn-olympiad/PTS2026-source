#include <bits/stdc++.h>
#include "perm.h"
#define LL long long

using namespace std;

const int N = 3e4 + 5;

int zs, ans[N], cc;
map <int, int> mp[N];

void init (int c, int t) {
  cc = c;
  return;
}

int schr (int l, int r, int x, int ll) {
  if (l == r) return l;
  int mid = l + r >> 1;
  zs = mp[ll][mid] ? mp[ll][mid] : query(ll, mid);
  mp[ll][mid] = zs;
  if (zs == x) {
    return schr(mid + 1, r, x, ll);
  } else {
    return schr(l, mid, x, ll);
  }
}

int schl (int l, int r, int x, int rr) {
  if (l == r) return l;
  int mid = l + r >> 1;
  zs = mp[mid + 1][rr] ? mp[mid + 1][rr] : query(mid + 1, rr);
  mp[mid + 1][rr] = zs;
  if (zs == x) {
    return schl(l, mid, x, rr);
  } else {
    return schl(mid + 1, r, x, rr);
  }
}

vector <int> perm (int n) {
  fill(ans, ans + n, -1);
  set <int> s;
  for (int i = 0; i < n; i++) {
    s.insert(i);
    mp[i].clear();
  }
  int l = 0, r = n - 1;
  if (cc == 9 || cc == 10) {
    l = r = 0;
  } else {
    while (l < r) {
      int mid = l + r >> 1;
      zs = mp[l][mid] ? mp[l][mid] : query(l, mid);
      mp[l][mid] = zs;
      if (zs) {
        r = mid;
      } else {
        l = mid + 1;
      }
    }
  }
  ans[l] = 0;
  s.erase(l);
  int sm = 0;
  if (l < n - r - 1) sm = 1;
  if (cc == 13 || cc == 14) {
    for (int i = 1; i < n; i++) {
      if (l == 0) {
        ans[++r] = i;
        continue;
      }
      if (r == n - 1) {
        ans[--l] = i;
        continue;
      }
      if (sm) {
        zs = mp[l - 1][r] ? mp[l - 1][r] : query(l - 1, r);
        mp[l - 1][r] = zs;
        if (zs == i) {
          ans[++r] = i;
        } else {
          ans[--l] = i;
        }
      } else {
        zs = mp[l][r + 1] ? mp[l][r + 1] : query(l, r + 1);
        mp[l][r + 1] = zs;
        if (zs == i) {
          ans[--l] = i;
        } else {
          ans[++r] = i;
        }
      }
    }
    vector <int> ret;
    for (int i = 0; i < n; i++) ret.emplace_back(ans[i]);
    return ret;
  }
  for (int i = 1; i < n;) {
    zs = mp[0][r] ? mp[0][r] : query(0, r);
    mp[0][r] = zs;
    if (l == 0 || zs == i) {
      int tmp = schr(r + 1, n - 1, i, l);
      ans[tmp] = i;
      s.erase(tmp);
      r = tmp;
    } else {
      int tmp = schl(0, l - 1, i, r);
      ans[tmp] = i;
      l = tmp;
      s.erase(tmp);
    }
    zs = mp[l][r] ? mp[l][r] : query(l, r);
    mp[l][r] = zs;
    i++;
    if (s.size()) {
      vector <int> v;
      for (auto j = s.lower_bound(l); i < zs; i++, j++) {
        ans[*j] = i;
        v.emplace_back(*j);
      }
      for (int j : v) s.erase(j);
    }
  }
  vector <int> ret;
  for (int i = 0; i < n; i++) ret.emplace_back(ans[i]);
  return ret;
}