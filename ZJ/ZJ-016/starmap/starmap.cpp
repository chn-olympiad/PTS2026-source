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

namespace Sol1 {
int n, K, id[25][25], cnt = 0;
bool vis[30];
bitset<30> lb[30], rep[30];
vector<int> qwq[1 << 8], key, hbt;
il bool ins(bitset<30> &x, bitset<30> &R) {
  ForDown(i, n * (n - 1) / 2 - 1, 0) if (x[i]) {
    if (!vis[i]) {
      ForDown(j, i - 1, 0) if (x[j] && vis[j])
        x ^= lb[j], R ^= rep[j];
      For(j, i + 1, cnt - 1) if (lb[j][i])
        lb[j] ^= x, rep[j] ^= R;
      hbt.eb(i);
      return lb[i] = x, rep[i] = R, vis[i] = true;
    }
    x ^= lb[i], R ^= rep[i];
  }
  return false;
}

void solve(int _n, int _K) {
  memset(vis, 0, sizeof vis);
  memset(rep, 0, sizeof rep);
  memset(lb, 0, sizeof lb);
  n = _n, K = _K;
  cnt = 0, key.clear(), hbt.clear();

  For(i, 1, n) For(j, i + 1, n) id[i][j] = cnt++;
  int ovo = 0;
  For(S, 1, (1 << n) - 1) if (__builtin_popcount(S) == K) {
    bitset<30> tmp{}, R{};
    vector<int> T;
    For(i, 1, n) if (S >> (i - 1) & 1) T.eb(i);
    qwq[S] = T;
    for (int u : T)
      for (int v : T)
        if (u < v)
          tmp[id[u][v]] = 1;
    R[ovo] = 1;
    if (ins(tmp, R))
      ovo++, key.eb(S);
  }
  int Ans = -1, T = -1;
  bitset<30> sel0;
  For(i, 1, n) For(j, i + 1, n) if (G[i][j]) sel0[id[i][j]] = 1;
  For(S, 0, (1 << ovo) - 1) {
    bitset<30> sel = sel0;
    For(i, 0, ovo - 1) if (S >> i & 1)
      sel ^= lb[hbt[i]];
    if (int(sel.count()) > Ans)
      Ans = sel.count(), T = S;
  }
  report(Ans);
  bitset<30> f;
  For(i, 0, ovo - 1) if ((T >> i & 1))
    f ^= rep[hbt[i]];
  For(i, 0, ovo - 1) if (f[i]) {
    vector<int> res = qwq[key[i]];
    invert(res);
  }
}

}

}

void init(int c, int t) {}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
  // cerr << "! " << k << '\n';
  memset(G, 0, sizeof G);
  For(i, 0, m - 1) G[u[i]][v[i]] = G[v[i]][u[i]] = 1;

  if (n <= 6)
    return Sol1::solve(n, k);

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
    For(_, 1, 4000000) {
      int x = rnd() % (n - 1) + 2, y = rnd() % (n - 1) + 2;
      while (x == y)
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

// Farewell.