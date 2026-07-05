#include "perm.h"

#include <bits/stdc++.h>

using namespace std;

#define il inline
#define fi first
#define se second
#define mkp make_pair
#define eb emplace_back
#define ssz(x) ((signed)((x).size()))
#define beg2ed(x) x.begin(), x.end()
#define For(i, j, k) for (int i = (j); i <= (k); i++)
#define ForDown(i, j, k) for (int i = (j); i >= (k); i--)

namespace {

using ll = long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

template <typename T> il void cmin(T &x, const T &y) { x = min(x, y); }
template <typename T> il void cmax(T &x, const T &y) { x = max(x, y); }

constexpr int MAXN = 3e4 + 5;
int L[MAXN], R[MAXN];
vector<int> todo[MAXN];

}

void init(int c, int t) {}
std::vector<int> perm(int n) {
  For(i, 1, n) L[i] = 1, R[i] = n;
  For(i, 1, n) todo[i].clear();
  for (int i = n - 1, pre = n; pre; i--) {
    if (!i) {
      L[0] = R[0] = 1;
      break;
    }
    int val = query(0, i - 1);
    if (val != pre) {
      L[val] = R[val] = i + 1;
      For(j, val + 1, pre - 1) cmin(R[j], i);
    }
    pre = val;
  }
  assert(L[0] == R[0]);
  int pre = 0, pos = L[0];
  ForDown(i, pos, 1) {
    int val = (i == 1) ? n : query(i - 1, n - 1);
    if (val != pre) {
      L[pre] = R[pre] = i;
      For(j, pre + 1, val - 1)
        cmax(L[j], i + 1);
      pre = val;
    }
  }
  For(i, 0, n - 1) todo[L[i]].eb(i);
  vector<int> Ans(n);
  priority_queue<pii, vector<pii>, greater<>> pq;
  For(i, 1, n) {
    for (int p : todo[i])
      pq.emplace(R[p], p);
    assert(!pq.empty());
    int v = pq.top().se;
    assert(i <= R[v]), pq.pop(), Ans[i - 1] = v;
  }
  return Ans;
}
