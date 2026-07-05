#include "perm.h"
#include <bits/stdc++.h>
#define F(i, a, b) for (int i = (a); i <= (b); ++i)
#define dF(i, a, b) for (int i = (a); i >= (b); --i)
using namespace std;
using i64 = long long;
using uint = unsigned int;
using u64 = unsigned long long;
using vec = vector<int>;
using pii = pair<int, int>;

void init(int c, int t) {
  
}

vec perm(int n) {
  vec a(n), b(n), p(n, -1);

  int x = n - 1;
  for (; x > 0; --x) {
    a[x - 1] = query(0, x - 1);
    if (!a[x - 1]) break;
  }
  p[x] = 0, a[n - 1] = b[0] = n;
  F(i, 1, x) b[i] = query(i, n - 1);
  F(i, x + 1, n - 1) if (a[i] != a[i - 1]) p[i] = a[i - 1];
  F(i, 0, x - 1) if (b[i] != b[i + 1]) p[i] = b[i + 1];

  vec ql(n), qr(n);
  F(i, 0, n - 1) ql[i] = 0, qr[i] = n - 1;
  F(i, 0, n - 1) if (p[i] >= 0) ql[p[i]] = qr[p[i]] = i;
  F(i, x, n - 1) if (p[i] >= 0)
    { F(j, p[i] + 1, a[i] - 1) qr[j] = min(qr[j], i - 1); }
  F(i, 0, x) if (p[i] >= 0)
    { F(j, p[i] + 1, b[i] - 1) ql[j] = max(ql[j], i + 1); }

  vector<vec> qu(n);
  F(i, 0, n - 1) {
    assert(ql[i] <= qr[i]);
    if (ql[i] < qr[i]) qu[ql[i]].push_back(i);
    else if (p[ql[i]] < 0) p[ql[i]] = i;
  }

  priority_queue<pii> qp;
  F(i, 0, n - 1) {
    for (int x : qu[i]) qp.push({-qr[x], x});
    if (p[i] < 0) {
      auto [d, u] = qp.top();
      p[i] = u, qp.pop();
    }
  }

  return p;
}
