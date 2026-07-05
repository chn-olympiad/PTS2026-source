#include <bits/stdc++.h>

using u32 = unsigned; constexpr u32 N{5005};

struct mint
{
private :
  u32 x; static constexpr u32 p{998244353}; using u128 = unsigned __int128; static constexpr u128 e{1}, L{(e << 92) / p};
  static inline u32 mod(u128 x) { return x - (x * L >> 92) * p; } friend inline std::ostream & operator << (std::ostream &os, mint x) { return os << x.x; }
public :
  inline mint(void) = default; inline mint(u32 x) : x{x} { } inline bool nonzero(void) const { return x; }
  friend inline mint operator * (mint a, mint b) { return mod(e * a.x * b.x); }
  inline void operator += (mint b) { x += b.x; if (x >= p) { x -= p; } } inline void operator -= (mint b) { if (x < b.x) { x += p; } x -= b.x; }
  static inline void get_inv(mint* iv) { iv[1].x = 1; for (u32 i{2}; i < N; i++) { iv[i].x = mod(e * (p - p / i) * iv[p % i].x); } }
};

using poly = std::vector<mint>;
inline poly operator * (const poly &a, const poly &b)
{
  poly c(a.size() + b.size() - 1);
  for (u32 i{0}; i < a.size(); i++) { if (a[i].nonzero()) { for (u32 j{0}; j < b.size(); j++) { if (b[j].nonzero()) { c[i + j] += a[i] * b[j]; } } } } return c;
}

u32 c, t, n, sz[N]; std::vector<u32> tr[N]; mint iv[N], ans; poly P[N];

void dfs(u32 u, u32 fa)
{
  sz[u] = 1; if (fa) { for (u32 &v : tr[u]) { if (v == fa) { std::swap(v, tr[u].back()); } } tr[u].pop_back(); }
  if (tr[u].empty()) { P[u] = {0, 1}; ans += 1; return; } for (u32 v : tr[u]) { dfs(v, u); sz[u] += sz[v]; }
  if (u > 1) { ans += sz[u]; } std::vector<poly> p(tr[u].size()), s(tr[u].size()); p[0] = s.back() = {1};
  for (u32 i{0}; i + 1 < tr[u].size(); i++) { p[i + 1] = p[i] * P[tr[u][i]]; } for (u32 i{tr[u].size() - 1}; i; i--) { s[i - 1] = s[i] * P[tr[u][i]]; }
  for (u32 i{0}; i < tr[u].size(); i++)
  {
    poly t{p[i] * s[i]}; u32 v{tr[u][i]}; if (P[u].size() <= P[v].size()) { P[u].resize(P[v].size() + 1); }
    for (u32 j{0}; j < t.size(); j++) if (t[j].nonzero()) for (u32 k{1}; k < P[v].size(); k++) if (P[v][k].nonzero())
    { mint x{k * iv[k + j] * P[v][k] * t[j]}; P[u][k + 1] += x; ans -= sz[v] * x; }
  }
}

inline void solve(void)
{
  std::cin >> n; for (u32 i{1}, u, v; i < n; i++) { std::cin >> u >> v; tr[u].emplace_back(v); tr[v].emplace_back(u); } dfs(1, 0);
  std::cout << ans << '\n'; ans = 0; for (u32 i{1}; i <= n; i++) { tr[i].clear(); tr[i].shrink_to_fit(); P[i].clear(); P[i].shrink_to_fit(); }
}

signed main(void)
{
  freopen("recollector.in", "r", stdin); freopen("recollector.out", "w", stdout); mint::get_inv(iv);
  std::cin.tie(nullptr) -> sync_with_stdio(false); std::cin >> c >> t; while (t--) { solve(); }
}
