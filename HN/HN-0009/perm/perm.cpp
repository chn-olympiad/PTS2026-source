#include <bits/stdc++.h>
#define ALL(v) begin(v), end(v)
#define PAR(v, l, r) v.data() + l, v.data() + r
#include "perm.h"

using u32 = uint32_t;
using i64 = int64_t;
using u64 = uint64_t;

void init(int c, int t) {}
std::vector<int> perm(int n) {
  std::vector<bool> val(n, false);
  std::vector<int> p(n, -1), q(n, -1);

  int z = 0;
  for (int mex = n; mex && z < n; ++z) {
    int nxt = z < n - 1 ? query(z + 1, n - 1) : 0;
    if (nxt < mex) val[p[z] = q[z] = mex = nxt] = true;
  }
  int zero = z - 1;
  for (int mex = 0; z <= n; ++z) {
    int nxt = z < n ? query(0, z - 1) : n;
    if (nxt > mex) val[p[z - 1] = q[z - 1] = mex] = true, mex = nxt;
  }

  int l = 0, r = n - 1, lv = p[l], rv = p[r];
  for (int v = n - 1; ~v; --v) {
    if (val[v]) continue;
    while (l < zero && ~p[l]) lv = ~q[l] ? q[l] : lv, ++l;
    while (r > zero && ~p[r]) rv = ~q[r] ? q[r] : rv, --r;
    if (~p[l])
      p[r] = v;
    else if (~p[r])
      p[l] = v;
    else
      p[lv > rv ? l : r] = v;
  }

  return p;
}