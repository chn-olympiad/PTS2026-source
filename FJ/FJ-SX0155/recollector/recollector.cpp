#include<bits/stdc++.h>
using namespace std;
using ll = long long;
constexpr ll N = 5000, mod = 998244353;
ll n, u, v, ver[N + 5], Next[N + 5], head[N + 5], tot, dist[N + 5], Ans, dp[N + 5][N + 5], Siz[N + 5];
ll f[N + 5][N + 5], g[N + 5][2], inv[N * 4 + 5], z[N + 5], l[N + 5];
ll qpow(ll x, ll y) {
  ll ans = 1;
  while(y) {
    if(y & 1) ans = ans * x % mod;
    x = x * x % mod;
    y >>= 1;
  }
  return ans;
}
void Add(int x, int y) {
  ver[++tot] = y, Next[tot] = head[x], head[x] = tot;
}
void dfs(int x, int fa) {
  if(ver[head[x]] == fa && Next[head[x]] == 0) {
    ++Siz[x];
    dist[x] = 1;
    dp[x][1] = 1;
    return;
  }
  int pep = 0, qwq = 0, Y;
  for(int i = head[x]; i; i = Next[i]) {
    int y = ver[i];
    if(y == fa) continue;
    dfs(y, x);
    ++qwq, Y = y;
    dist[x] = max(dist[x], dist[y] + 1);
    Siz[x] += Siz[y];
  }
  if(qwq == 1) {
    ++Siz[x];
    for(int i = 1; i <= dist[Y]; ++i) dp[x][i + 1] = dp[Y][i];
    return;
  }
  vector<int> h;
  l[0] = 0;
  bool op = 0;
  memset(g, 0, sizeof(g));
  for(int i = head[x]; i; i = Next[i]) {
    int y = ver[i];
    h.push_back(y);
    ++pep;
    for(int j = 1; j <= l[pep]; ++j) f[j][pep] = f[j][pep - 1];
    l[pep] = l[pep - 1];
    if(y == fa) {
      continue;
    }
    if((ver[Next[i]] != fa && Next[i] != 0) || !(ver[Next[i]] == fa && Next[Next[i]] == 0)) {
      if(l[pep] == 0) {
        for(int i = 1; i <= dist[y]; ++i) f[i][pep] = dp[y][i];
        l[pep] = dist[y];
      } else {
        for(int i = 1; i <= l[pep] + dist[y]; ++i) f[i][pep] = 0;
        for(int i = l[pep]; i >= 1; --i)
          for(int j = dist[y]; j >= 1; --j) (f[i + j][pep] += f[i][pep - 1] * dp[y][j] % mod) %= mod;
        l[pep] += dist[y];
      }
    }
  }
  reverse(h.begin(), h.end());
  ll r = 0, Ok = 0, Now = 0;
  op = 0;
  for(auto y : h) {
    --pep;
    if(y == fa) {
      op ^= 1;
      continue;
    }
    for(int i = 1; i <= l[pep] + Siz[x]; ++i) z[i] = 0;
    if(Ok == 0 || pep == 0) {
      if(Ok == 0) for(int i = 1; i <= l[pep]; ++i) (z[i] += f[i][pep]) %= mod;
      else for(int j = 1; j <= Ok; ++j) (z[j] += g[j][op]) %= mod;
    } else {
      for(int i = 1; i <= l[pep]; ++i) for(int j = 1; j <= Ok; ++j) (z[i + j] += f[i][pep] * g[j][op] % mod) %= mod;
    }
    r = 0;
    for(int i = 1; i <= dist[y]; ++i) {
      for(int j = 1; j <= l[pep] + Ok; ++j) {
        (dp[x][i + 1] += dp[y][i] * z[j] % mod * i % mod * inv[i + j] % mod) %= mod;
        (r += dp[y][i] * z[j] % mod * i % mod * inv[i + j] % mod) %= mod;
      }
    }
    r = (1 - r + mod + mod) % mod;
    (Ans += r * Siz[y] % mod) %= mod;
    ++Now;
    if(pep > 0) {
      if(Ok == 0) {
        for(int i = 1; i <= dist[y]; ++i) g[i][op ^ 1] = dp[y][i];
        Ok = dist[y];
      } else {
        for(int i = 1; i <= Ok + dist[y]; ++i) g[i][op ^ 1] = 0;
        for(int i = Ok; i >= 1; --i)
          for(int j = dist[y]; j >= 1; --j) (g[i + j][op ^ 1] += g[i][op] * dp[y][j] % mod) %= mod;
        Ok += dist[y];
      }
    }
    op ^= 1;
  }
  ++Siz[x];
}
void res(int w) {
  for(int i = 1; i <= tot; ++i) ver[i] = Next[i] = 0;
  for(int i = 1; i <= n; ++i) head[i] = dist[i] = Siz[i] = 0;
  tot = 0;
  for(int i = 0; i <= n; ++i) for(int j = 0; j <= n; ++j) dp[i][j] = 0;
}
void solve() {
  cin >> n;
  res(n);
  for(int i = 1; i < n; ++i) {
    cin >> u >> v;
    Add(u, v), Add(v, u);
  }
  dfs(1, 0);
  cout << Ans << endl;
  Ans = 0;
}
int main() {
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  for(int i = 1; i <= 20000; ++i) inv[i] = qpow(i, mod - 2);
  int c, t;
  cin >> c >> t;
  while(t--) {
    solve();
  }
  return 0;
}
