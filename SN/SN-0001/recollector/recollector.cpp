#include <bits/stdc++.h>
using namespace std;
using ll = long long;

constexpr int N = 5000 + 5;
constexpr int mod = 998244353;
namespace Basic {
  int add(int x, int y) { x += y; if (x >= mod) x -= mod; return x; }
  int dec(int x, int y) { x -= y; if (x < 0) x += mod; return x; }
  void ad(int &x, int y) { x += y; if (x >= mod) x -= mod; }
  void de(int &x, int y) { x -= y; if (x < 0) x += mod; }
  int neg(int x) { return x ? mod - x : 0; }

  int qpow(int a, int b) {
    int r = 1;
    while (b) {
      if (b & 1) r = 1ll * r * a % mod;
      a = 1ll * a * a % mod, b >>= 1;
    }
    return r;
  }
  int inv(int x) { return qpow(x, mod - 2); }
  int Inv[N];
  void inv_init() {
    for (int i = 1; i < N; i++) {
      Inv[i] = inv(i);
    }
  }
}
using namespace Basic;

int n;
vector<int> G[N];
int siz[N], mdep[N];
int ans, f[N][N][2], P[N][N], g[N][2];
// int tot;
int h[N], H[N];
void dfs(int u, int fa) {
  siz[u] = 1, mdep[u] = 1;
  int k = 0;
  for (int v : G[u]) {
    if (v == fa) continue;
    dfs(v, u);
    if (mdep[v] + 1 > mdep[u]) {
      mdep[u] = mdep[v] + 1;
      k = v;
    }
    // memset(g, 0, sizeof(g));
    // for (int i = 0; i < siz[u]; i++) {
    //   for (int j = 0; j < siz[v]; j++) {
    //     ad(g[i + j][1], 1ll * f[u][i][1] * P[v][j] % mod);
    //     ad(g[i + j][0], 1ll * f[u][i][0] * P[v][j] % mod);
    //     ad(g[i + j][1], 1ll * f[u][i][0] * P[v][j] % mod * siz[v] % mod * j % mod);
    //   }
    // }
    // for (int i = 0; i <= siz[u] + siz[v]; i++) {
    //   f[u][i][0] = g[i][0], f[u][i][1] = g[i][1];
    // }
    siz[u] += siz[v];
  }
  if (!k) return P[u][1] = 1, void();
  // cerr << u << ":::::::::::::\n";
  memset(h, 0, sizeof(h));
  h[0] = 1;
  int totLen = 0;
  for (int v : G[u]) {
    if (v == k || v == fa) continue;
    for (int i = totLen; i >= 0; i--) {
      for (int j = mdep[v]; j >= 1; j--) {
        ad(h[i + j], 1ll * h[i] * P[v][j] % mod);
      }
      h[i] = 0;
    }
    totLen += mdep[v];
  }
  fill(P[u], P[u] + mdep[u] + 1, 0);
  for (int i = 2; i <= mdep[u]; i++) {
    for (int s = 0; s <= totLen; s++) {
      ad(P[u][i], 1ll * P[k][i - 1] * h[s] % mod * (i - 1) % mod * Inv[s + i - 1] % mod);
      ad(ans, 1ll * P[k][i - 1] * h[s] % mod * (i - 1) % mod * Inv[s + i - 1] % mod * siz[k] % mod);
    }
  }
  for (int i = totLen; i >= 0; i--) {
    for (int j = mdep[k]; j >= 1; j--) {
      ad(h[i + j], 1ll * h[i] * P[k][j] % mod);
    }
    h[i] = 0;
  }
  totLen += mdep[k];
  for (int v : G[u]) {
    if (v == k || v == fa) continue;
    int low = -1;
    for (int j = 1; j <= mdep[v]; j++) {
      if (P[v][j]) {
        low = j; break;
      }
    }
    // cerr << v << " " << mdep[v] << " " << low << "\n";
    // assert(low != -1);
    int coe = inv(P[v][low]);
    for (int i = low; i <= totLen; i++) {
      H[i - low] = h[i];
      for (int j = low + 1; j <= mdep[v] && j <= i; j++) {
        de(H[i - low], 1ll * H[i - j] * P[v][j] % mod);
      }
      // H[i - low] = 1ll * H[i - low] * inv(P[v][low]) % mod;
      H[i - low] = 1ll * H[i - low] * coe % mod;
    }
    for (int i = low + 1; i <= mdep[v] + 1; i++) {
      for (int s = 0; s <= totLen - low; s++) {
        ad(P[u][i], 1ll * P[v][i - 1] * H[s] % mod * (i - 1) % mod * Inv[s + i - 1] % mod);
        ad(ans, 1ll * P[v][i - 1] * H[s] % mod * (i - 1) % mod * Inv[s + i - 1] % mod * siz[v] % mod);
      }
    }
  }
  // cerr << u << ":\n";
  // for (int i = 1; i <= mdep[u]; i++) {
  //   cerr << P[u][i] << " \n"[i == mdep[u]];
  // }
}

void solve() {
  cin >> n;
  for (int i = 1; i <= n; i++) {
    G[i].clear();
  }
  for (int i = 1; i < n; i++) {
    int u, v; cin >> u >> v;
    G[u].push_back(v), G[v].push_back(u);
  }
  // tot = 0;
  ans = 0, dfs(1, -1);
  // cout << tot << "?\n";
  ans = neg(ans);
  for (int i = 2; i <= n; i++) {
    ad(ans, siz[i]);
  }
  cout << ans << "\n";
}

int main() {
  // freopen("recollector5.in", "r", stdin);
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  ios::sync_with_stdio(false);
  cin.tie(nullptr), cout.tie(nullptr);

  inv_init();

  int task, tests; cin >> task >> tests;
  while (tests--) {
    solve();
  }

  // cerr << clock() * 1e3 / CLOCKS_PER_SEC << " ms\n";
}
// g++ -o T recollector.cpp -O2 -std=c++14 -fsanitize=undefined,address