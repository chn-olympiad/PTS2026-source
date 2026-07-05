#include <bits/stdc++.h>
#define eb emplace_back
#define pii pair <int, int>
#define rep(i, l, r) for (int i (l); i <= (r); ++ i)
#define rrp(i, l, r) for (int i (r); i >= (l); -- i)
using namespace std;
constexpr int N = 2e3 + 5, M = 2e5 + 5, P = 998244353;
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
namespace sub1 {
  int n;
  vector <int> e[N];
  vector <int> vec[N * 3];
  int id[N][N], tot;
  int f[N * 3][N * 3];
  int check (int x, int y) {
    if (f[x][y] > -2) return f[x][y];
    if (f[y][x] > -2) return f[x][y] = - f[y][x];
    int k = min (vec[x].size (), vec[y].size ());
    rep (i, 0, k - 1) {
      int p = check (vec[x][i], vec[y][i]);
      if (! p) continue;
      return f[x][y] = p;
    }
    if (vec[x].size () > vec[y].size ()) return f[x][y] = 1;
    if (vec[y].size () > vec[x].size ()) return f[x][y] = -1;
    return f[x][y] = 0;
  }
  void dfs (int u, int fa) {
    if (id[fa][u]) return ;
    id[fa][u] = ++ tot;
    int now = id[fa][u];
    for (auto v : e[u]) {
      if (v == fa) continue;
      dfs (v, u);
      vec[now].eb (id[u][v]);
    }
    sort (vec[now].begin (), vec[now].end (), [&] (int x, int y) { return check (x, y) == 1; });
  }
  vector <pii> ret;
  void Dfs (int u, int fa) {
    ret.eb (pii (fa, u));
    for (auto v : e[u]) {
      if (v == fa) continue;
      Dfs (v, u);
    }
  }
  void man () {
    rep (i, 0, N * 3 - 1) rep (j, 0, N * 3 - 1) f[i][j] = -2;
    n = rd ();
    rep (i, 2, n) {
      int u (rd ()), v (rd ());
      e[u].eb (v), e[v].eb (u);
    }
    rep (u, 1, n) {
      dfs (u, 0);
    }
    for (int m (rd ()); m; -- m) {
      int s (rd ()), t (rd ()); rd (), rd ();
      int r (rd ());
      int sum (1);
      ret.clear ();
      Dfs (s, 0);
      int i;
      for (auto p : ret) if (p.second == t) i = id[p.first][p.second];
      for (auto p : ret) if (check (id[p.first][p.second], i) == 1) ++ sum;
      printf ("%d\n", sum <= r);
    }
  }
}
namespace sub2 {
  int n, deg[100005], rt;
  bool check (int x, int y, int r) {
    if (x == rt) {
      if (y == x) return 1;
      return r > 1;
    }
    if (y == x) return 1;
    if (y == rt) return r > 1;
    return r > 2;
  }
  void man () {
    n = rd ();
    rep (i, 2, n) {
      ++ deg[rd ()], ++ deg[rd ()];
    }
    rep (i, 1, n) if (deg[i] == n - 1) rt = i;
    for (int m (rd ()); m; -- m) {
      int s (rd ()), t (rd ()), ox (rd ()), oy (rd ()), r (rd ());
      set <int> X, Y;
      if (! ox) X.insert (s);
      else {
        X.insert (s), X.insert (t);
        if (s != t) X.insert (rt);
      }
      if (! oy) Y.insert (t);
      else {
        Y.insert (s), Y.insert (t);
        if (s != t) Y.insert (rt);
      }
      int ret (0);
      for (auto x : X) for (auto y : Y) ret += check (x, y, r);
      printf ("%d\n", ret);
    }
  }
}
namespace sub3 {
  int n;
  vector <int> e[100005];
  int dep[100005], pa[100005];
  void dfs (int u, int fa) {
    dep[u] = dep[fa] + 1;
    pa[u] = fa;
    for (auto v : e[u]) if (v ^ fa) dfs (v, u);
  }
  void man () {
    n = rd ();
    rep (i, 2, n) {
      int u (rd ()), v (rd ());
      e[u].eb (v), e[v].eb (u);
    }
    dfs (1, 0);
    for (int m (rd ()); m; -- m) {
      int s (rd ()), t (rd ()), ox (rd ()), oy (rd ()), r (rd ());
      if (s == t) puts ("1");
      else {
        if (ox + oy == 0) {
          puts ("0"); continue;
        }
        int sum (1);
        while (s != t) {
          if (dep[s] < dep[t]) swap (s, t);
          s = pa[s];
          ++ sum;
        }
        if (ox && oy) printf ("%d\n", sum); else puts ("1");
      }
    }
  }
}
namespace sub4 {
  int n;
  vector <int> e[100005];
  vector <int> vec[300005];
  int tot;
  map <int, int> id[100005];
  int check (int x, int y) {
    if (x == y) return 0;
    int k = min (vec[x].size (), vec[y].size ());
    rep (i, 0, k - 1) {
      int p = check (vec[x][i], vec[y][i]);
      if (! p) continue;
      return p;
    }
    if (vec[x].size () > vec[y].size ()) return 1;
    if (vec[y].size () > vec[x].size ()) return -1;
    return 0;
  }
  void dfs (int u, int fa) {
    if (id[fa].find (u) != id[fa].end ()) return ;
    id[fa][u] = ++ tot;
    int now = id[fa][u];
    for (auto v : e[u]) {
      if (v == fa) continue;
      dfs (v, u);
      vec[now].eb (id[u][v]);
    }
    sort (vec[now].begin (), vec[now].end (), [&] (int x, int y) { return check (x, y) == 1; });
  }
  vector <pii> ret;
  void Dfs (int u, int fa) {
    ret.eb (pii (fa, u));
    for (auto v : e[u]) {
      if (v == fa) continue;
      Dfs (v, u);
    }
  }
  void man () {
    n = rd ();
    rep (i, 2, n) {
      int u (rd ()), v (rd ());
      e[u].eb (v), e[v].eb (u);
    }
    rep (u, 1, n) {
      dfs (u, 0);
    }
    for (int m (rd ()); m; -- m) {
      int s (rd ()), t (rd ()); rd (), rd ();
      int r (rd ());
      if (s == t) puts ("1");
      else {
        if (id[s].find (t) != id[s].end ()) {
          if (! check (vec[id[0][s]][0], id[s][t])) puts ("1"); else puts ("0");
        } else puts ("0");
      }
    }
  }
}
int32_t main () {
  freopen ("industry.in", "r", stdin);
  freopen ("industry.out", "w", stdout);
  int c (rd ());
  if (c == 1) sub2::man ();
  if (c == 2) sub3::man ();
  if (c >= 3 && c <= 4) sub4::man (); 
  if (c > 4) sub1::man ();
}