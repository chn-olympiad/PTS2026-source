// recollector
// start coding at: 8:30

#include<bits/stdc++.h>
#define rep(i,l,r) for (int i = l; i <= r; i ++)
#define rrp(i,l,r) for (int i = l; i >= r; i --)
using namespace std;
const int N = 5005, mod = 998244353;
inline int pls(int x, int y) { return x + y >= mod ? x + y - mod : x + y; }
inline void inc(int &x, int y) { x = pls(x, y); }

int power(int x, int y = mod - 2) {
  int ans = 1;
  for (; y; y >>= 1, x = 1LL * x * x % mod)
    if (y & 1) ans = 1LL * ans * x % mod;
  return ans;
}

int n, ans;
vector<int> g[N];
int sz[N], len[N];

void reinit() {
  fill_n(len, n + 1, 0), fill_n(sz, n + 1, 0);
  rep (i, 1, n) vector<int>().swap(g[i]);
}

void dfs(int x) {
  sz[x] = len[x] = 1;
  for (auto y : g[x]) {
    g[y].erase(find(g[y].begin(), g[y].end(), x));
    dfs(y), sz[x] += sz[y];
  }
  sort(g[x].begin(), g[x].end(), [&](int x, int y) {
    return len[x] < len[y];
  });
  if (g[x].size()) len[x] += len[g[x].back()];
}

int inv[N], dp[N][N];

void Div(int a[], int b[], int c[], int n, int m) {
  c[0] = 0;
  static int ct[N];
  int pos = 0;
  while (b[pos] == 0) pos ++;
  rep (i, 0, m - pos) ct[i] = power(b[i + pos]);
  rep (i, 0, n - pos) {
    c[i] = a[i + pos];
    rep (j, 1, min(i, m - pos)) {
      c[i] = (c[i] + 1LL * (mod - b[j + pos]) * c[i - j]) % mod;
    }
    c[i] = 1LL * c[i] * ct[0] % mod;
  }
}

void work(int x) {
  rep (i, 0, len[x]) dp[x][i] = 0;
  if (g[x].empty()) return void(dp[x][1] = 1);
  for (auto y : g[x]) work(y); // solve son
  // count answer
  static int f[N], h[N][2], tmp[N][2], tt[N];
  fill_n(f, sz[x] + 1, 0);
  rep (i, 0, sz[x]) h[i][0] = h[i][1] = 0;
  h[0][0] = 1;
  int now = 0;
  for (auto y : g[x]) {
    inc(ans, sz[y]);
    rep (i, 0, now + len[y]) tmp[i][0] = tmp[i][1] = 0;
    rep (i, 1, len[y]) rep (j, 0, now) {
      tmp[i + j][0] = (tmp[i + j][0] + 1LL * dp[y][i] * h[j][0]) % mod;
      tmp[i + j][1] = (tmp[i + j][1] + 1LL * dp[y][i] * 
        (h[j][1] + 1LL * h[j][0] * sz[y] % mod * i % mod)) % mod;
    }
    now += len[y];
    rep (i, 0, now) h[i][0] = tmp[i][0], h[i][1] = tmp[i][1];
  }
  rep (i, 1, now) ans = (ans + 1LL * (mod - inv[i]) * h[i][1]) % mod;
  f[0] = 1, now = 0;
  int lson = g[x].back();
  for (auto y : g[x]) {
    if (y == lson) {
      rep (i, 1, len[y]) rep (j, 0, now) {
        dp[x][i + 1] = (dp[x][i + 1] + 1LL * f[j] * i % mod * inv[i + j] % mod * dp[y][i]) % mod;
      }
    }
    rep (i, 0, now + len[y]) tt[i] = 0;
    rep (i, 1, len[y]) rep (j, 0, now) {
      tt[i + j] = (tt[i + j] + 1LL * f[j] * dp[y][i]) % mod;
    }
    now += len[y];
    rep (i, 0, now) f[i] = tt[i];
  }
  // cerr << ":::" << x << '\n';
  // rep (i, 0, now) cerr << f[i] << " \n"[i == now];
  // for (auto y : g[x]) cerr << y << ' '; cerr << '\n';
  for (auto y : g[x]) if (y != lson) {
    Div(f, dp[y], tt, now, len[y]);
    // cerr << "::::" << x << ' ' << y << '\n';
    // rep (i, 1, now - len[y]) cerr << tt[i] << " \n"[i == now - len[y]];
    rep (i, 1, len[y]) rep (j, 0, now - len[y])
      dp[x][i + 1] = (dp[x][i + 1] + 1LL * tt[j] * i % mod * inv[i + j] % mod * dp[y][i]) % mod;
  }
  // rep (i, 1, len[x]) cerr << dp[x][i] << " \n"[i == len[x]];
}

void fakemain() {
  cin >> n;
  rep (i, 1, n - 1) {
    int u, v; cin >> u >> v;
    g[u].push_back(v), g[v].push_back(u);
  }
  rep (i, 1, n) inv[i] = power(i);
  ans = 0, dfs(1), work(1), cout << ans << '\n';
  reinit();
}

signed main() {
  ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  int c, T = 1;
  cin >> c >> T;
  while (T --) fakemain();
  return 0;
}
