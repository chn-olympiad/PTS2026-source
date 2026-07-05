#include <bits/stdc++.h>
using namespace std;
using tp = int;
using ll = long long int;
constexpr ll INF = 1e18;
#define FULL(v) begin(v), end(v)
#define ALL(v, l, r) begin(v) + l, begin(v) + r + 1

template <typename T>
bool ckmax(T &x, T y) {
   if (y > x) return x = y, 1;
   return 0;
}
template <typename T>
bool ckmin(T &x, T y) {
   if (y < x) return x = y, 1;
   return 0;
}

constexpr tp mod = 998244353;
tp norm(tp x) { return x + (x < 0) * mod - (x >= mod) * mod; }
void add(tp &x, tp y) { x = norm(x + y); }
tp pow(tp x, tp y) {
   tp z = 1;
   for (; y; x = 1ll * x * x % mod, y >>= 1)
      if (y & 1) z = 1ll * z * x % mod;
   return z;
}

constexpr tp N = 5005;
tp n;
array<vector<tp>, N> e;
array<tp, N> dep, siz, h, inv, v;
array<array<tp, N>, N> f, g, s, p;

void dfs(tp u, tp fa) {
   tp m = 0, sz = 0, sum = 0;
   dep[u] = 1, siz[u] = 1;
   for (auto vi : e[u]) if (vi != fa) dfs(vi, u), ckmax(dep[u], dep[vi] + 1), siz[u] += siz[vi];
   for (auto vi : e[u]) if (vi != fa) v[++m] = vi;
   if (m == 0) return f[u][1] = 1, void();
   s[m + 1][0] = 1;
   for (tp i = m; i > 0; --i) {
      for (tp x = 0; x <= sz + dep[v[i]]; ++x) s[i][x] = 0;
      for (tp x = 0; x <= sz; ++x)
         for (tp y = 1; y <= dep[v[i]]; ++y) add(s[i][x + y], 1ll * s[i + 1][x] * f[v[i]][y] % mod);
      sz += dep[v[i]];
   }
   sum = sz, sz = 0, p[0][0] = 1;
   for (tp i = 1; i <= m; ++i) {
      for (tp x = 0; x <= sum - dep[v[i]]; ++x) h[x] = 0;
      for (tp x = 0; x <= sz; ++x)
         for (tp y = 0; y <= sum - sz - dep[v[i]]; ++y) add(h[x + y], 1ll * p[i - 1][x] * s[i + 1][y] % mod);
      for (tp x = 1; x <= dep[v[i]]; ++x)
         for (tp y = 0; y <= sum - dep[v[i]]; ++y) add(g[v[i]][x], 1ll * x * inv[x + y] % mod * f[v[i]][x] % mod * h[y] % mod);
      for (tp x = 0; x <= sz + dep[v[i]]; ++x) p[i][x] = 0;
      for (tp x = 0; x <= sz; ++x)
         for (tp y = 1; y <= dep[v[i]]; ++y) add(p[i][x + y], 1ll * p[i - 1][x] * f[v[i]][y] % mod);
      sz += dep[v[i]];
   }
   for (tp i = 1; i <= m; ++i)
      for (tp j = 1; j <= dep[v[i]]; ++j) add(f[u][j + 1], 1ll * g[v[i]][j] % mod);
   return ;
}

tp WORK() {
   cin >> n;
   for (tp i = 0; i <= n; ++i) {
      e[i].clear(), e[i].shrink_to_fit();
      dep[i] = siz[i] = h[i] = v[i] = 0;
      for (tp j = 0; j <= n; ++j) f[i][j] = g[i][j] = p[i][j] = s[i][j] = 0;
   }
   for (tp i = 1, u, v; i < n; ++i)
      cin >> u >> v, e[u].emplace_back(v), e[v].emplace_back(u);
   dfs(1, 0);
   tp ans = 0;
   for (tp i = 2; i <= n; ++i) {
      tp cur = 0;
      for (tp j = 1; j <= dep[i]; ++j) add(cur, g[i][j]);
      add(ans, 1ll * norm(1 - cur) * siz[i] % mod);
   }
   cout << ans << "\n";
   return 0;
}

tp divv(tp x, tp y) { return 1ll * x * inv[y] % mod; }

int main() {
   freopen("recollector.in", "r", stdin), freopen("recollector.out", "w", stdout);
   ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
   for (tp i = 1; i < N; ++i) inv[i] = pow(i, mod - 2);
   tp c, t = 1; cin >> c >> t;
   while (t--) WORK();
   return 0;
}

//I never lose.