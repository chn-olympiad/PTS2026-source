#include <bits/stdc++.h>
#define int long long
#define rep(i, l, r) for (int i (l); i <= (r); ++ i)
#define rrp(i, l, r) for (int i (r); i >= (l); -- i)
#define pii pair <int, int>
#define eb emplace_back
using namespace std;
constexpr int N = 5e3 + 5, P = 998244353;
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
int f[N][N], n, sz[N], tmp[N], h[N];
vector <int> e[N];
int g[N], sum[N], inv[N], ans;
int md[N], smd[N];
void add (int &x, int y) {
  x += y;
  if (x >= P) x -= P;
}
int S;
void dfs (int u, int fa) {
  sz[u] = 0;
  f[u][0] = 1;
  md[u] = smd[u] = 0;
  for (auto v : e[u]) {
    if (v == fa) continue;
    dfs (v, u);
    if (md[v] > md[u]) {
      smd[u] = max (md[u], smd[v]), md[u] = md[v];
    } else if (md[v] > smd[u]) smd[u] = md[v];
    add (ans, sz[v]);
    memset (g, 0, sizeof g);
    rep (i, 0, sz[u]) {
      if (! f[u][i]) continue;
      rep (j, 1, sz[v]) {
        (g[i + j] += f[u][i] * f[v][j]) %= P;
      }
    }
    swap (f[u], g), sz[u] += sz[v];
  }
  ++ md[u];
  if (smd[u]) ++ smd[u];
  S += smd[u];
  memset (tmp, 0, sizeof tmp);
  for (auto v : e[u]) {
    if (v == fa) continue;
    memset (g, 0, sizeof g);
    rep (i, 0, sz[u]) g[i] = f[u][i];
    int fst (1);
    while (! f[v][fst]) ++ fst;
    int d = qpow (f[v][fst], P - 2);
    rep (i, 0, sz[u]) {
      if (i + fst > sz[u]) g[i] = 0;
      else g[i] = g[i + fst] * d % P;
    }
    rep (j, 0, sz[u] - sz[v]) {
      rep (i, 1, smd[v] - fst) {
        if (! f[v][fst + i] || i > j) continue;
        int w = (P - f[v][i + fst]) * d % P;
        (g[j] += w * g[j - i]) %= P;
      }
      if (smd[v] == md[v]) continue;
      int i = md[v] - fst;
      if (! i || i > j) continue;
      int w = (P - f[v][i + fst]) * d % P;
      (g[j] += w * g[j - i]) %= P;
    }
    rep (i, 0, sz[v]) {
      if (! f[v][i]) continue;
      int sum (0);
      rep (j, 0, sz[u] - sz[v]) {
        if (! g[j]) continue;
        int val = f[v][i] * g[j] % P * i % P * inv[i + j] % P;
        (ans += (P - val) * sz[v]) %= P;
        add (tmp[i + 1], val);
      }
    }
  }
  ++ sz[u];
  rep (i, 0, sz[u]) f[u][i] = tmp[i];
  if (sz[u] == 1) f[u][1] = 1;
  int sum (0);
}
void solve () {
  memset (f, 0, sizeof f);
  n = rd ();
  ans = 0;
  rep (i, 1, n) e[i].clear (), sum[i] = 0;
  rep (i, 2, n) {
    int u (rd ()), v (rd ());
    e[u].eb (v), e[v].eb (u);
  } dfs (1, 0);
  cout << ans <<endl;
}
int32_t main () {
  freopen ("recollector.in", "r", stdin);
  freopen ("recollector.out", "w", stdout);
  rep (i, 0, N - 1) inv[i] = qpow (i, P - 2);
  rd ();
  for (int T (rd ()); T; -- T) solve ();
}