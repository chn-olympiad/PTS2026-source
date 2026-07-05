#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
#define fo(i,a,b) for(int i=(a);i<=(b);i++)
using arr = vector<int>;
using pii = pair<int, int>;
using p3 = tuple<int, int, int>;
int C, T, n, m, k, p;
arr u, v;
namespace sub1234 {
constexpr int N = 20;
vector<arr> V;
int G[N][N], ans;
int inv (arr x) {
  int n = x.size() - 1;
  int delt = 0;
  fo (i, 1, n) fo (j, i + 1, n) {
    int &p = G[x[i]][x[j]];
    if (p == 0)
      delt++, p = 1;
    else
      delt--, p = 0;
  }
  return delt;
}
void dfs (int dep, arr cur) {
  if (dep == k + 1) {
    V.push_back (cur);
    return ;
  }
  for (int i = cur.back() + 1; i <= n; i++) {
    auto tmp = cur;
    tmp.push_back (i);
    dfs (dep + 1, tmp);
  }
}

void main() {
  dfs (1, {0});
  ans = m;
  vector<arr> res;
  fo (i, 0, m - 1) G[u[i]][v[i]] = 1;
  for (auto i : V) {
    int delt = inv (i);
    if (delt > 0)  ans += delt, res.push_back (i);
    else  inv (i);
  }
  report (ans);
  for (auto i : res) {
    invert (vector<int> (i.begin() + 1, i.end() ) );
  }
}
}
namespace sub567 {
constexpr int N = 505;
int inq[N][N];
void main() {
  bitset<N> G[N];
  queue<pii> Q;
  vector<arr> V;
  fo (i, 0, m - 1)
  G[u[i]][v[i]] = 1;
  int ans = m;
  fo (i, 1, n) fo (j, i + 1, n) {
    inq[i][j] = 0;
    if (G[i][j] == 0)  Q.push ({i, j}), inq[i][j] = 1;
  }

  auto cont = [&] (int u, int v) -> int{
    if (u > v) swap (u, v);
    return G[u][v] == 1;
  };
  auto Set = [&] (int u, int v, int val) {
    if (u > v) swap (u, v);
    G[u][v] = val;
  };
  auto Inq = [&] (int u, int v)->int& {
    if (u > v) swap (u, v);
    return inq[u][v];
  };
  while ( (!Q.empty() ) && p >= 0) {
    auto [u, v] = Q.front();
    Q.pop();
    if (cont (u, v) == 1)  continue;
    fo (i, 1, n) {
      int x = i;
      if (u == x || v == x || u == v)  continue;
      if (cont (u, x) == 0 && cont (v, x) == 0 && p >= 0) {
        m += 3, p--;
        Set (u, x, 1), Set (v, x, 1), Set (u, v, 1);
        V.push_back ({u, v, x});
      } else if (cont (u, x) == 0 && p >= 0) {
        if (!Inq (v, x) )
          Q.push ({v, x}), Inq (v, x) = 1;
        Set (u, x, 1), Set (v, x, 0), Set (u, v, 1);
        m++, p--;
        V.push_back ({u, v, x});
      } else if (cont (v, x) == 0 && p >= 0) {
        if (!Inq (u, x) )
          Q.push ({u, x}), Inq (u, x) = 1;
        Set (u, x, 0), Set (v, x, 1), Set (u, v, 1);
        m++, p--;
        V.push_back ({u, v, x});
      }
    }
    //cerr << "m=" << m << "\n";
  }
  report (m);
  for (auto i : V)
    invert (i);
}
}
void init (int c, int t) {
  C = c, T = t;
}

void starmap (int n, int m, int k, int p, std::vector<int> u,
              std::vector<int> v) {
  ::n = n, ::m = m, ::k = k, ::u = u, ::v = v, ::p = p;
  if (5 <= C && C <= 7)
    return sub567::main();
  if (1 <= C && C <= 4)
    return sub1234::main();
}

