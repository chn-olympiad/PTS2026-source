#include <bits/stdc++.h>
using namespace std;
#define LJY main
#define within :
#define For(i, j, k) for(int i = (j); i <= (k); i++)
#define ForDown(i, j, k) for(int i = (j); i >= (k); i--)
typedef long long ll;
const int N = 5005, mod = 998244353;
ll qpow(ll a, int k) {ll s = 1; while(k) {if(k & 1) s = s * a % mod; a = a * a % mod; k >>= 1;} return s;}
int read() {
  char ch = getchar(); int x = 0, f = 1;
  while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
  while(ch >= '0' && ch <= '9') x = x * 10 + ch - '0', ch = getchar();
  return x * f;
}
int n, Mn[N], Mx[N], siz[N]; ll inv[N], f[N][N], dp[N], tmp[N], res[N], ans;
vector<int> G[N];
void dfs(int u, int fa) {
  if(G[u].size() - (bool)fa == 0) {f[u][1] = 1; Mn[u] = Mx[u] = siz[u] = 1; return;}
  siz[u] = 0; for(int v within G[u]) if(v != fa) dfs(v, u), siz[u] += siz[v];
  Mn[u] = Mx[u] = 0; dp[0] = 1;
  for(int v within G[u]) if(v != fa) {
    memset(tmp, 0, sizeof(tmp));
    For(i, Mn[u], Mx[u]) For(j, Mn[v], Mx[v])
      tmp[i + j - Mn[u] - Mn[v]] = (tmp[i + j - Mn[u] - Mn[v]] + dp[i - Mn[u]] * f[v][j]) % mod;
    Mn[u] += Mn[v]; Mx[u] += Mx[v];
    For(i, Mn[u], Mx[u]) dp[i - Mn[u]] = tmp[i - Mn[u]];
  } // For(i, 0, Mx[u] - Mn[u]) cerr << dp[i] << ' '; cerr << endl;
  for(int v within G[u]) if(v != fa) {
    // cerr << "$ " << u << ' ' << v << endl;
    memset(res, 0, sizeof(res));
    For(i, Mn[u], Mx[u]) tmp[i - Mn[u]] = dp[i - Mn[u]];
    For(i, 0, Mx[u] - Mn[u] - (Mx[v] - Mn[v])) {
      ll t = tmp[i] * qpow(f[v][Mn[v]], mod - 2) % mod; res[i] = t;
      // cerr << i << ' ' << tmp[i] << ' ' << f[v][Mn[v]] << ' ' << t << endl;
      For(j, 0, Mx[v] - Mn[v]) tmp[i + j] = (tmp[i + j] + (mod - t) * f[v][j + Mn[v]]) % mod;
    }
    // For(i, 0, Mx[u] - Mn[u] - (Mx[v] - Mn[v])) cerr << res[i] << ' '; cerr << endl;
    For(i, 0, Mx[u] - Mn[u] - (Mx[v] - Mn[v])) For(j, Mn[v], Mx[v]) {
      ll coef = f[v][j] * res[i] % mod * j % mod * inv[i + Mn[u] - Mn[v] + j] % mod;
      f[u][j + 1] = (f[u][j + 1] + coef) % mod;
      ans = (ans + (siz[u] - siz[v]) * coef) % mod;
    }
  } siz[u]++; Mn[u] = 1e9, Mx[u] = 0;
  for(int v within G[u]) if(v != fa) Mn[u] = min(Mn[u], Mn[v]), Mx[u] = max(Mx[u], Mx[v]);
  Mn[u]++, Mx[u]++;
  // cerr << u << ' ' << Mn[u] << ' ' << Mx[u] << endl;
  // For(i, Mn[u], Mx[u]) cerr << f[u][i] << ' '; cerr << endl;
}
void ljy() {
  n = read(); ans = 0; For(i, 1, n) G[i].clear();
  For(i, 1, n) For(j, 1, n) f[i][j] = 0;
  For(i, 1, n - 1) {
    int u = read(), v = read();
    G[u].emplace_back(v); G[v].emplace_back(u);
  } dfs(1, 0); printf("%lld\n", ans);
}
signed LJY() {
  freopen("recollector.in", "r", stdin); freopen("recollector.out", "w", stdout);
  For(i, 1, N - 1) inv[i] = qpow(i, mod - 2);
  read(); int T = read(); while(T--) ljy();}