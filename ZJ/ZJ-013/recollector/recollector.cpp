#include <bits/stdc++.h>

using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;

constexpr int N = 5000;
constexpr u32 P = 998244353;

u32 inv[N + 1];
u32 f[N][N + 1], g[N + 1];

void inc(u32 &a, u32 b) {
  a += b;
  if (a >= P) {
    a -= P;
  }
}

u32 qmi(u32 a, int k) {
  u32 ans = 1;
  for (; k; k /= 2, a = 1ULL * a * a % P) {
    if (k % 2) {
      ans = 1ULL * ans * a % P;
    }
  }
  return ans;
}

void solve() {
  int n;
  std::cin >> n;

  std::vector<std::vector<int>> adj(n);
  for (int i = 0; i < n - 1; i++) {
    int u, v;
    std::cin >> u >> v;
    u--;
    v--;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  u32 ans = 0;
  memset(f, 0, sizeof f);
  std::vector<int> siz(n), dep(n), son(n, -1);
  auto dfs = [&](auto self, int x, int p) -> void {
    siz[x] = dep[x] = 1;
    for (auto y : adj[x]) {
      if (y == p) {
        continue;
      }
      self(self, y, x);
      siz[x] += siz[y];
      dep[x] = std::max(dep[x], dep[y] + 1);
      if (son[x] == -1 || dep[y] > dep[son[x]]) {
        son[x] = y;
      }
    }
    if (son[x] == -1) {
      f[x][1] = 1;
      return;
    }
    memset(g, 0, sizeof g);
    g[0] = 1;
    int sum = 0;
    for (auto y : adj[x]) {
      if (y == p || y == son[x]) {
        continue;
      }
      for (int i = sum; i >= 0; i--) {
        for (int j = 1; j <= dep[y]; j++) {
          inc(g[i + j], 1ULL * g[i] * f[y][j] % P);
        }
        g[i] = 0;
      }
      sum += dep[y];
    }
    for (int i = 0; i <= sum; i++) {
      for (int j = 1; j <= dep[son[x]]; j++) {
        u32 c = 1ULL * g[i] * j % P * inv[i + j] % P * f[son[x]][j] % P;
        inc(f[x][j + 1], c);
        inc(ans, 1ULL * siz[son[x]] * c % P);
      }
    }
    for (int i = sum; i >= 0; i--) {
      for (int j = 1; j <= dep[son[x]]; j++) {
        inc(g[i + j], 1ULL * g[i] * f[son[x]][j] % P);
      }
      g[i] = 0;
    }
    sum += dep[son[x]];
    for (auto y : adj[x]) {
      if (y == p || y == son[x]) {
        continue;
      }
      int k = 0;
      while (f[y][k] == 0) {
        k++;
      }
      u32 iv = qmi(f[y][k], P - 2);
      for (int i = k; i <= sum; i++) {
        u32 s = g[i];
        for (int j = k + 1; j <= std::min(i + 1, dep[y]); j++) {
          inc(s, P - 1ULL * g[i - j] * f[y][j] % P);
        }
        g[i - k] = 1ULL * s * iv % P;
      }
      for (int i = sum - k + 1; i <= sum; i++) {
        g[i] = 0;
      }
      for (int i = 0; i <= sum; i++) {
        for (int j = 1; j <= dep[y]; j++) {
          u32 c = 1ULL * g[i] * j % P * inv[i + j] % P * f[y][j] % P;
          inc(f[x][j + 1], c);
          inc(ans, 1ULL * siz[y] * c % P);
        }
      }
      for (int i = sum - dep[y]; i >= 0; i--) {
        for (int j = 1; j <= dep[y]; j++) {
          inc(g[i + j], 1ULL * g[i] * f[y][j] % P);
        }
        g[i] = 0;
      }
    }
  };
  dfs(dfs, 0, -1);

  u32 sum = 0;
  for (int i = 1; i < n; i++) {
    inc(sum, siz[i]);
  }
  ans = P - ans;
  inc(sum, ans);

  std::cout << sum << "\n";
}

int main() {
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  inv[1] = 1;
  for (int i = 2; i <= N; i++) {
    inv[i] = 1ULL * (P - P / i) * inv[P % i] % P;
  }

  int c, t;
  std::cin >> c >> t;

  while (t--) {
    solve();
  }

  return 0;
}