#include <bits/stdc++.h>
#include "starmap.h"
#define man main
#define eb emplace_back
#define bp __builtin_popcount
#define pii pair <int, int>
#define rep(i, l, r) for (int i (l); i <= (r); ++ i)
#define rrp(i, l, r) for (int i (r); i >= (l); -- i)
using namespace std;
constexpr int N = 500 + 5, M = 2e5 + 5, P = 998244353;
inline int rd () {
  int x (0), f (1);
  char ch = getchar ();
  while (! isdigit (ch)) {
    if (ch == '-') f = -1;
    ch = getchar ();
  }
  while (isdigit (ch)) {
    x = (x << 1) + (x << 3) + (ch ^ 48);
    ch = getchar ();
  }
  return x * f;
}
int qpow (int x, int y) {
  int ret (1);
  for (; y; y >>= 1, x = x * x % P) if (y & 1) ret = ret * x % P;
  return ret;
}
bool vis[1 << 28];
vector <pii> vec;
int C;
vector <int> tmp;
void init (int c, int t) {
  C = c;
}
int deg[N];
int e[N][N];
int id[N][N], cnt;
void starmap (int n, int m, int k, int p, vector <int> u, vector <int> v) {
  if (C && C <= 2) {
    cnt = 0;
    rep (i, 1, n) rep (j, i + 1, n) id[i][j] = cnt ++;
    for (auto p : vec) vis[p.first] = 0;
    tmp.clear ();
    vec.clear ();
    rep (i, 0, (1 << n) - 1) {
      if (bp (i) == k) {
        int s (0);
        rep (j, 0, n - 1) {
          if (~ i >> j & 1) continue;
          rep (k, j + 1, n - 1) {
            if (~ i >> k & 1) continue;
            s |= 1 << id[j + 1][k + 1];
          }
        }
        tmp.eb (s);
      }
    }
    int s (0);
    rep (i, 0, m - 1) s |= 1 << id[u[i]][v[i]];
    vec.eb (pii (s, 0));
    vis[s] = 1;
    queue <int> q; q.push (1);
    while (! q.empty ()) {
      int u (q.front ()); q.pop ();
      for (auto p : tmp) {
        int v = vec[u - 1].first ^ p;
        if (vis[v]) continue;
        vis[v] = 1;
        vec.eb (pii (v, u));
        q.push (vec.size ());
        if (bp (v) == n * (n - 1) / 2) {
          report (n * (n - 1) / 2);
          int u (vec.size ());
          while (1) {
            int v = vec[u - 1].second;
            if (! v) break;
            int s = vec[u - 1].first ^ vec[v - 1].first, t (0);
            vector <int> ret;
            rep (i, 1, n) {
              rep (j, i + 1, n) {
                if (s >> id[i][j] & 1) t |= 1 << i, t |= 1 << j;
              }
            } 
            rep (i, 1, n) if (t >> i & 1) ret.eb (i);
            invert (ret);
            u = v;
          }
          return ;
        }
      }
    }
    int mxid (0);
    rep (i, 1, vec.size () - 1) {
      if (bp (vec[mxid].first) < bp (vec[i].first)) mxid = i;
    }
    report (bp (vec[mxid].first));
    int u (mxid + 1);
    while (1) {
      int v = vec[u - 1].second;
      if (! v) break;
      int s = vec[u - 1].first ^ vec[v - 1].first, t (0);
      vector <int> ret;
      rep (i, 1, n) {
        rep (j, i + 1, n) {
          if (s >> id[i][j] & 1) t |= 1 << i, t |= 1 << j;
        }
      } 
      rep (i, 1, n) if (t >> i & 1) ret.eb (i);
      invert (ret);
      u = v;
    }
    return ;
  }
  rep (i, 1, n) deg[i] = n - 1;
  rep (i, 0, m - 1) -- deg[u[i]], -- deg[v[i]];
  int sum (0);
  if (k & 1) k = 3; else k = 2;
  rep (i, 1, n) sum += deg[i] % (k - 1);
  report (n * (n - 1) / 2 - sum / 2);
  rep (i, 1, n) {
    rep (j, 1, n) e[i][j] = i != j;
  }
  rep (i, 0, m - 1) e[u[i]][v[i]] = e[v[i]][u[i]] = 0;
  rep (i, 2, n) {
    rep (j, i + 1, n) {
      if (e[i][j]) {
        invert ({1, i, j});
        e[i][j] ^= 1, e[1][i] ^= 1, e[1][j] ^= 1;
      }
    }
  }
  int las (0);
  rep (i, 2, n) {
    if (e[1][i]) {
      if (las) invert ({1, las, i}), las = 0; else las = i;
    }
  }
}