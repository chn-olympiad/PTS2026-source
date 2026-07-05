#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef long long ll;

#define cfor(i, a, b) for (int i = a; i <= b; i++)
#define ofor(i, a, b) for (int i = a; i < b; i++)
#define bfor(i, a, b) for (int i = a; i >= b; i--)
#define mset(a, x) memset(a, x, sizeof(a))
#define lowbit(x) (x & (-x))
const int X = 3e4 + 5;
const int inf = 0x3f3f3f3f;

int C, T;

void init(int c, int t) {
  C = c, T = t;
  return;
}

map<pair<int, int>, int> res;
int qry(int l, int r) {
  if (res.count({l, r})) return res[{l, r}];
  else return res[{l, r}] = query(l, r);
}

int fa[X];

int Find(int u) {
  if (fa[u] == u) return u;
  return fa[u] = Find(fa[u]);
}

void Merge(int u, int v) {
  u = Find(u), v = Find(v);
  if (u != v) fa[u] = v;
  return;
}

vector<int> perm(int n) {
  // init
  int l, r;
  vector<int> ans(n, -1);
  res.clear();
  cfor (i, 0, n) fa[i] = i;

  // find 0
  int L = -1, R = n - 1;
  while (R - L > 1) {
    int mid = (L + R) / 2;
    if (qry(1, mid) == 0) L = mid;
    else R = mid;
  }
  l = r = R;
  ans[R] = 0;
  res[{R, R}] = 1;
  Merge(R, R + 1);

  // find 1 to n-1
  for (int k = 1; k < n; k++) {
    // k: to be guessed
    if (qry(l, r) > k) {
      int pos = Find(l);
      ans[pos] = k;
      Merge(pos, pos + 1);
      // cout << "guessing " << k << ", (rand)pos = " << pos << "\n";
      continue;
    }

    // leftwards
    int L = -1, R = l;
    while (R - L > 1) {
      int mid = (L + R) / 2;
      if (qry(mid, r) > k) L = mid;
      else R = mid;
    }
    if (L != -1) {
      l = L;
      ans[L] = k;
      Merge(L, L + 1);
      // cout << "guessing " << k << ", pos = " << L << "\n";
      continue;
    }

    // rightwards
    L = r, R = n;
    while (R - L > 1) {
      int mid = (L + R) / 2;
      if (qry(l, mid) > k) R = mid;
      else L = mid;
    }
    if (R != n) {
      r = R;
      ans[R] = k;
      Merge(R, R + 1);
      // cout << "guessing " << k << ", pos = " << R << "\n";
      continue;
    }
    // cout << "Error.\n";
  }
  // for (int x: ans) cout << x << " "; cout << "\n";
  return ans;
}