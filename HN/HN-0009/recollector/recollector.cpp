#include <bits/stdc++.h>
#define ALL(v) begin(v), end(v)
#define PAR(v, l, r) v.data() + l, v.data() + r

using u32 = uint32_t;
using i64 = int64_t;
using u64 = uint64_t;

const int N = 5E3 + 5, MOD = 998244353;
void Add(int &x, i64 y) { x = (x + y) % MOD; }
void Add(int &x, int y) {
  if ((x += y) >= MOD) x -= MOD;
}
int Power(int a, int b) {
  int r = 1;
  for (; b; b >>= 1, a = i64(a) * a % MOD)
    if (b & 1) r = i64(r) * a % MOD;
  return r;
}
int Inv(int a) { return Power(a, MOD - 2); }
std::array<int, N> inv;
void Make() {
  for (int i = 1; i < N; ++i) inv[i] = Inv(i);
}

int n, ans;
std::array<std::vector<int>, N> adj;

std::array<int, N> siz, sum;
std::array<std::array<int, N>, N> f;
void Dp(int u, int fa) {
  int cap = 0;
  std::vector<int> son;
  for (int v : adj[u])
    if (v - fa) Dp(v, u), son.push_back(v), cap += siz[v];

  if (son.empty()) return void(siz[u] = f[u][1] = 1);
  for (int i = 0; i <= cap + 1; ++i) sum[i] = f[u][i] = 0;
  auto apply = [&](int v) {
    for (int i = siz[u]; ~i; sum[i--] = 0)
      for (int j = 1; j <= siz[v]; ++j) Add(sum[i + j], i64(sum[i]) * f[v][j]);
    siz[u] += siz[v];
  };
  sum[siz[u] = 0] = 1;
  for (int v : son) apply(v);
  for (int v : son) {
    siz[u] -= siz[v];
    int d = 1;
    while (!f[v][d]) ++d;
    int coef = Inv(f[v][d]);
    for (int i = 0; i <= siz[u]; ++i) {
      sum[i] = i64(sum[i + d]) * coef % MOD;
      for (int j = d; j <= siz[v]; ++j)
        Add(sum[i + j], i64(MOD - sum[i]) * f[v][j]);
    }
    for (int i = d; i <= siz[v]; ++i) {
      int tmp = 0;
      for (int j = 0; j <= siz[u]; ++j) Add(tmp, i64(inv[i + j]) * sum[j]);
      tmp = i64(tmp) * i % MOD * f[v][i] % MOD;
      Add(f[u][i + 1], tmp), Add(ans, i64(MOD - tmp) * siz[v]);
    }
    apply(v), Add(ans, siz[v]);
  }
  ++siz[u];
}

void Proc() {
  std::cin >> n;
  for (int i = 1; i <= n; ++i) adj[i].clear();
  for (int i = 1, u, v; i < n; ++i)
    std::cin >> u >> v, adj[u].push_back(v), adj[v].push_back(u);

  ans = 0, Dp(1, 0), std::cout << ans << '\n';
}

int main() {
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  Make();

  int c, t;
  std::cin >> c >> t;
  while (t--) Proc();

  return 0;
}