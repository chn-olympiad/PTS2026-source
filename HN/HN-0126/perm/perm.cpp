#include "perm.h"
#include <bits/stdc++.h>

using namespace std;

const int MAXN = 3e4 + 5;

struct Node {
  int x, l, r;

  bool operator <(const Node &i) const {
    return r - l < i.r - i.l;
  }
} a[MAXN];

vector<int> realp;
int n, m, subtask, T, pre[MAXN], suf[MAXN], L[MAXN], R[MAXN], vis[MAXN];

void init(int c, int t) {
  subtask = c;
  return;
}

int getpre(int r) {
  if (pre[r] == -1) pre[r] = (r == n - 1 ? n : query(0, r));
  return pre[r];
}

int getsuf(int l) {
  if (suf[l] == -1) suf[l] = (!l ? n : query(l, n - 1));
  return suf[l];
}

int Find() {
  //if (getpre(0)) return 0;
  /*int l = 0, r = n - 1;
  while (l < r) {
    int mid = (l + r) >> 1;
    getpre(mid) ? r = mid : l = mid + 1;
  }
  return l;*/
  for (int i = n - 1; i >= 0; i--) {
    if (!getpre(i)) return i + 1;
  }
  return 0;
}

/*void solve1() { // p[0] = 0
  realp[0] = 0;
  vector<int> ve;
  for (int i = 1, x = 0; i < n; i = a[x]) {
    for (; x < n && (a[x] = query(0, x)) <= i; x++);
    realp[x] = i, vis[i] = 1;
  }
  for (int i = n - 1; i; i--) {
    if (!vis[i]) ve.push_back(i);
  }
  for (int i = 1; i < n; i++) {
    if (realp[i] == -1) {
      realp[i] = ve.back(), ve.pop_back();
    }
  }
  //cout << '\n';
}*/

void solve2() {
  int u = Find();
  realp[u] = 0, vis[0] = u;
  //cout << realp[4] << ' ' << pre[u] << '\n';
  for (int i = getpre(u), x = u; i < n; ) {
    for (; x < n && getpre(x) <= i; x++);
    realp[x] = i, vis[i] = x;
    //if (query(u, x))
    for (; i < pre[x]; i++) R[i] = x - 1;
  }
  //cout << realp[4] << '\n';
  for (int i = getsuf(u), x = u; i < n; ) {
    for (; x >= 0 && getsuf(x) <= i; x--);
    realp[x] = i, vis[i] = x;
    for (; i < suf[x]; i++) L[i] = x + 1;
  }
  //cout << realp[4] << '\n';
  for (int i = 1; i < pre[u]; i++) {
    R[i] = min(R[i], u - 1);
  }
  for (int i = 1; i < suf[u]; i++) {
    L[i] = max(L[i], u + 1);
  }
  m = 0;
  set<int> se;
  for (int i = 0; i < n; i++) {
    if (realp[i] == -1) se.insert(i);// cout << i << ' ';
  }
  //cout << '\n';
  for (int i = 0; i < n; i++) {
    if (vis[i] == -1) {
      a[++m] = {i, L[i], R[i]};
      //if (T == 4) cout << i << ' ' << L[i] << ' ' << R[i] << '\n';
    }
  }
  sort(a + 1, a + m + 1);
  for (int i = 1; i <= m; i++) {
    auto it = se.lower_bound(a[i].l);
    if (it == se.end()) {
      //cout << " | " << T << ' ' << n << ' ' << u << ' ';
      cout << "fff\n"; return ;
    }
    realp[*it] = a[i].x, se.erase(it);
  }
  /*for (int i = 0; i < n; i++) {
    cout << realp[i] << ' ';
  }
  cout << '\n';*/
}

vector<int> perm(int inputn) {
  n = inputn, realp.resize(n), T++;
  for (int i = 0; i < n; i++) {
    realp[i] = -1, vis[i] = -1;
    pre[i] = suf[i] = -1;
    L[i] = 0, R[i] = n - 1;
    //cout << realp[i] << ' ';
  }
  //cout << '\n';
  solve2();
  return realp;
}
