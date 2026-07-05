#include <bits/stdc++.h>
#define F(i, a, b) for (int i = (a); i <= (b); ++i)
#define dF(i, a, b) for (int i = (a); i >= (b); --i)
using namespace std;
using i64 = long long;
using i128 = __int128;
using uint = unsigned int;
using u64 = unsigned long long;
using u128 = unsigned __int128;
using vec = vector<int>;
const int N = 5e3 + 5;
const uint P = 998244353;

uint qPow(uint x, int y) {
  uint res = 1;
  for (; y; x = 1ull * x * x % P, y >>= 1)
    if (y & 1) res = 1ull * res * x % P;
  return res;
}
uint add(uint x, uint y) { return x += y, min(x - P, x); }
uint sub(uint x, uint y) { return x -= y, min(x + P, x); }

int n; vec e[N];

int siz[N], wc[N]; uint iv[N], dp[N][N], f[N][N], g[N], h[N], ans;
void Dfs1(int u, int fa) {
  siz[u] = 1, wc[u] = 0;
  for (int v : e[u]) if (v != fa) {
    Dfs1(v, u), siz[u] += siz[v];
    if (siz[v] > siz[wc[u]]) wc[u] = v;
  }
}

void Dfs2(int u, int fa) {
  F(i, 0, n) dp[u][i] = f[u][i] = 0;
  if (siz[u] == 1) return dp[u][1] = 1, void();
  int cur = 0; f[u][0] = 1;
  for (int v : e[u]) if (v != fa && v != wc[u]) {
    Dfs2(v, u);
    F(i, 0, cur + siz[v]) g[i] = 0;
    F(i, 0, cur) if (f[u][i]) F(j, 0, siz[v])
      g[i + j] = add(g[i + j], 1ull * f[u][i] * dp[v][j] % P);
    F(i, 0, cur + siz[v]) f[u][i] = g[i];
    cur += siz[v];
  }
  int v = wc[u]; Dfs2(v, u);
  F(i, 0, cur + siz[v]) g[i] = 0;
  F(i, 0, cur) if (f[u][i])
    F(j, 0, siz[v]) if (dp[v][j]) {
      uint w = 1ull * f[u][i] * dp[v][j] % P;
      g[i + j] = add(g[i + j], w);
      w = 1ull * w * j % P * iv[i + j] % P;
      dp[u][j + 1] = add(dp[u][j + 1], w);
      ans = add(ans, 1ull * (siz[u] - siz[v] - 1) * w % P);
    }
  F(i, 0, cur + siz[v]) f[u][i] = g[i];
  for (int v : e[u]) if (v != fa && v != wc[u]) {
    int k = siz[v] + 1;
    F(i, 0, siz[v]) if (dp[v][i]) { k = i; break; }
    if (k > siz[v]) continue;
    F(i, 0, siz[u] - siz[v]) g[i] = f[u][i + k];
    F(i, 0, siz[v] - k) h[i] = dp[v][i + k];
    int ivv = qPow(h[0], P - 2);
    F(i, 0, siz[u] - siz[v]) {
      F(j, 1, min(siz[v] - k, i))
        g[i] = sub(g[i], 1ull * g[i - j] * h[j] % P);
      g[i] = 1ull * g[i] * ivv % P;
    }
    F(i, 0, siz[v] - k) if (h[i])
      F(j, 0, siz[u] - siz[v]) if (g[j]) {
        uint w = 1ull * h[i] * g[j] % P * (i + k) % P * iv[i + j + k] % P;
        dp[u][i + 1 + k] = add(dp[u][i + 1 + k], w);
        ans = add(ans, 1ull * (siz[u] - siz[v] - 1) * w % P);
      }
  }
}

void mian() {
  cin >> n, ans = 0;
  F(i, 1, n - 1) {
    int u, v; cin >> u >> v;
    e[u].push_back(v), e[v].push_back(u);
  }
  Dfs1(1, 0), Dfs2(1, 0), cout << ans << "\n";
  F(u, 1, n) e[u].clear();
}

int main() {
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  ios::sync_with_stdio(0);
  cin.tie(0), cout.tie(0);
  F(i, 1, N - 1) iv[i] = qPow(i, P - 2);
  int cid, _; cin >> cid >> _; while (_--) mian();
  return 0;
}