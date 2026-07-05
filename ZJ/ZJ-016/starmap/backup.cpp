#include "starmap.h"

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

bool G[505][505], flg[505];
mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());

}

void init(int c, int t) {}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
  // cerr << "! " << k << '\n';
  memset(G, 0, sizeof G);
  For(i, 0, m - 1) G[u[i]][v[i]] = G[v[i]][u[i]] = 1;

  if (k % 4 == 0) {
    For(i, 1, n) For(j, i + 1, n) if ((i != 1 || j != 2) && !G[i][j]) {
      G[i][j] ^= 1, G[1][2] ^= 1;
    }
    report(n * (n - 1) / 2 - (!G[1][2]));
  } else if (k % 4 == 2) {
    report(n * (n - 1) / 2);
  } else {
    For(i, 2, n) flg[i] = G[1][i];
    int cur = m, Ans = m;
    auto oper = [&](int x, int y) {
      int dlt = 3 - (G[x][y] + flg[x] + flg[y]) * 2;
      cur += dlt, G[x][y] ^= 1, flg[x] ^= 1, flg[y] ^= 1;
      if (k % 4 == 1) {
        x = 2, y = 3;
        dlt = 3 - (G[x][y] + flg[x] + flg[y]) * 2;
        cur += dlt, G[x][y] ^= 1, flg[x] ^= 1, flg[y] ^= 1;
      }
    };
    For(x, 2, n) For(y, x + 1, n) if (!G[x][y]) oper(x, y);
    For(_, 1, 5000000) {
      int x = rnd() % (n - 1) + 2, y = rnd() % (n - 1) + 2;
      while (x == y || (k % 4 == 1 && min(x, y) == 2 && max(x, y) == 3))
        x = rnd() % (n - 1) + 2, y = rnd() % (n - 1) + 2;
      if (x > y)
        swap(x, y);
      int pre = cur;
      oper(x, y);
      if (pre > cur)
        oper(x, y);
      cmax(Ans, cur);
    }
    // cerr << Ans << '\n';
    report(Ans);
  }
}
