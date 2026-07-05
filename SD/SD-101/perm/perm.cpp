#include <bits/stdc++.h>
#include "perm.h"

namespace Solution {
using i64 = int64_t;
using u64 = uint64_t;

static constexpr int N = 3e4 + 10;
int n, a[N], pre[N], suf[N], lt, rt, p0;
bool vis[N];
std::set<int> last;

template <typename T>
T min(T x1, T x2) { return x1 < x2 ? x1 : x2; }

void init(int c, int t) {
  // last.reserve(N);
}

void lptr() {
  int lst = -1;
  for (lt = 0; lt < n - 1; ++lt) {
    int cur = query(lt + 1, n - 1);
    if (cur == lst) continue;
    a[lt] = cur;
    vis[cur] = true;
    lst = cur;
    // std::cerr<<"LT "<<lt<<' '<<cur<<'\n';
    if (cur == 0) {
      p0 = lt;
      return;
    }
  }
}

void rptr() {
  int lst = -1;
  for (rt = n - 1; rt > 0; --rt) {
    if (a[rt] == 0) return;
    int cur = query(0, rt - 1);
    if (cur == lst) continue;
    a[rt] = cur;
    vis[cur] = true;
    lst = cur;
    // std::cerr<<"RT "<<rt<<' '<<cur<<'\n';
    if (cur == 0) {
      p0 = rt;
      return;
    }
  }
}

void fillEmpty() {
  last.clear();
  int cnt = 0;
  for (int i = 0; i < n; ++i) {
    if (a[i] == -1) ++cnt;
    if (!vis[i]) {
      last.insert(i);
    }
  }
  // std::cerr<<last.size()<<' '<<cnt<<'\n';
  for (int i = p0 + 1; i < n; ++i) {
    if (a[i] == -1) {
      auto it = last.upper_bound(suf[i]);
      // std::cerr<<i<<' '<<last.size()<<'\n';
      // std::cerr<<(it==last.end())<<'\n';
      a[i] = *it;
      last.erase(it);
    }
  }
  for (int i = p0 - 1; i >= 0; --i) {
    if (a[i] == -1) {
      auto it = last.upper_bound(pre[i]);
      a[i] = *it;
      last.erase(it);
    }
  }
}

void main(int _n) {
  n = _n;
  for (int i = 0; i < n; ++i) {
    a[i] = -1;
    pre[i] = suf[i] = 0;
    vis[i] = false;
  }

  lptr();
  if (lt == n - 1 and a[n - 2] != 0) {
    a[lt] = 0;
    p0 = n - 1;
    // return;
  }
  rptr();

  for (int i = n - 1; i > p0; --i) {
    if (a[i] == -1) suf[i] = suf[i + 1];
    else suf[i] = a[i];
  }
  for (int i = 0; i < p0; ++i) {
    if (a[i] == -1) pre[i] = pre[i - 1];
    else pre[i] = a[i];
  }

  fillEmpty();
  return;
}
}

void init(int c, int t) {
  Solution::init(c, t);
}
std::vector<int> perm(int n) {
  Solution::main(n);
  return std::vector<int> {Solution::a, Solution::a + n};
}
