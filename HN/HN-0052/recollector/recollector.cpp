// g++ -std=c++14 -Wall -O2 -fsanitize=address,undefined -o recollector recollector.cpp && ./recollector
#include <bits/stdc++.h>

// #define int int64_t

const int kMaxN = 5e3 + 5, kMod = 998244353;

int cid, n, ans;
int sz[kMaxN], len[kMaxN], f[kMaxN][kMaxN], iv[kMaxN];
std::vector<int> G[kMaxN];

int qpow(int bs, int idx = kMod - 2) {
  int ret = 1;
  for (; idx; idx >>= 1, bs = 1ll * bs * bs % kMod)
    if (idx & 1)
      ret = 1ll * ret * bs % kMod;
  return ret;
}

inline int add(int x, int y) { return (x + y) >= kMod ? (x + y - kMod) : (x + y); }
inline int sub(int x, int y) { return (x < y) ? (x - y + kMod) : (x - y); }
inline void inc(int &x, int y) { (x += y) >= kMod ? (x -= kMod) : x; }
inline void dec(int &x, int y) { (x -= y) < 0 ? (x += kMod) : x; }

void dfs(int u, int fa) {
  static int g[kMaxN] = {0}, tmp[kMaxN] = {0};
  sz[u] = len[u] = 0;
  for (auto v : G[u]) {
    if (v == fa) continue;
    dfs(v, u);
  }
  std::fill_n(f[u], n + 1, 0);
  std::fill_n(g, n + 1, 0);
  g[0] = 1;
  for (auto v : G[u]) {
    if (v == fa) continue;
    for (int i = 0; i <= sz[u]; ++i) tmp[i] = g[i], g[i] = 0;
    for (int i = 0; i <= sz[u]; ++i)
      for (int j = 1; j <= sz[v]; ++j)
        g[i + j] = (g[i + j] + 1ll * tmp[i] * f[v][j]) % kMod;
    sz[u] += sz[v], len[u] = std::max(len[u], len[v] + 1);
  }
  for (auto v : G[u]) {
    if (v == fa) continue;
    int mi = sz[v] + 1, inv = 0;
    for (int i = sz[v]; i; --i)
      if (f[v][i])
        mi = i;
    assert(mi != sz[v] + 1);
    inv = qpow(f[v][mi]);
    for (int i = 0; i <= sz[u]; ++i) tmp[i] = g[i];
    for (int i = 0; i <= sz[u] - sz[v]; ++i) {
      tmp[i] = 1ll * tmp[i + mi] * inv % kMod;
      for (int j = mi; j <= sz[v]; ++j) dec(tmp[i + j], 1ll * tmp[i] * f[v][j] % kMod);
    }
    for (int i = 0; i <= sz[u] - sz[v]; ++i) {
      if (!tmp[i]) continue;
      for (int j = 1; j <= sz[v]; ++j) {
        inc(f[u][j + 1], 1ll * j * iv[i + j] % kMod * tmp[i] % kMod * f[v][j] % kMod);
        inc(ans, 1ll * sz[v] * i % kMod * iv[i + j] % kMod * tmp[i] % kMod * f[v][j] % kMod);
      }
    }
  }
  ++sz[u];
  if (sz[u] == 1) f[u][1] = 1;
  // std::cerr << u << " : ";
  // for (int i = 0; i <= sz[u]; ++i) std::cerr << f[u][i] << ' ';
  // std::cerr << '\n';
}

void dickdreamer() {
  std::cin >> n; ans = 0;
  for (int i = 1; i <= n; ++i) G[i].clear(), iv[i] = qpow(i);
  for (int i = 1; i < n; ++i) {
    int u, v;
    std::cin >> u >> v;
    G[u].emplace_back(v), G[v].emplace_back(u);
  }
  dfs(1, 0);
  std::cout << ans << '\n';
}

int32_t main() {
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  std::ios::sync_with_stdio(0), std::cin.tie(0), std::cout.tie(0);
  int T = 1;
  std::cin >> cid >> T;
  while (T--) dickdreamer();
  // std::cerr << 1.0 * clock() / CLOCKS_PER_SEC << "s\n";
  return 0;
}