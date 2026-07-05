#include "bits/stdc++.h"

int main(int argc, char* argv[]) { return 0; }

struct icecream {
  using ll = long long;
  using vi = std::vector<int>;
  using vl = std::vector<ll>;

  static constexpr int mod = 998244353;

  int n;
  vi fa;
  vi tar;
  vi inv;
  std::vector<bool> heavy;
  std::vector<vi> e;

  std::pair<int, int> foo(int x, int ff) {
    int pr = 1;
    int hlen = 0;
    int sum = 0;
    for (auto i : e[x]) {
      if (i == ff) continue;
      auto ret = foo(i, x);
      pr = 1ll * pr * ret.first % mod;
      if (heavy[i]) hlen = ret.second;
      sum += ret.second;
    }
    if (hlen != 0) pr = 1ll * pr * hlen % mod * inv[sum] % mod;
    return std::make_pair(pr, hlen + 1);
  }

  void dfs(int idx) {
    if (idx == n) {
      int pr = foo(0, 0).first;
      for (int i = 1; i < n; i++) {
        int cnt = 0;
        for (int x = i; x != 0; x = fa[x]) {
          if (!heavy[x]) cnt++;
        }
        tar[i] = (tar[i] + 1ll * pr * cnt) % mod;
      }
      return;
    }
    bool flag = false;
    for (auto i : e[idx]) {
      if (i == fa[idx]) continue;
      heavy[i] = true;
      flag = true;
      dfs(idx + 1);
      heavy[i] = false;
    }
    if (!flag) dfs(idx + 1);
  }

  void bar(int x, int ff) {
    for (auto i : e[x]) {
      if (i == ff) continue;
      fa[i] = x;
      bar(i, x);
    }
  }

  int qpow(int x, int y) {
    int ret = 1;
    while (y != 0) {
      if ((y & 1) != 0) ret = 1ll * ret * x % mod;
      x = 1ll * x * x % mod;
      y >>= 1;
    }
    return ret;
  }

  void brute() {
    n = reed;
    e.assign(n, vi());
    fa.assign(n, 0);
    tar.assign(n, 0);
    heavy.resize(n);
    inv.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) inv[i] = qpow(i, mod - 2);
    for (int i = 1; i < n; i++) {
      int u = reed; u--;
      int v = reed; v--;
      e[u].push_back(v);
      e[v].push_back(u);
    }
    bar(0, 0);
    dfs(0);
    int ans = 0;
    for (int i = 1; i < n; i++) ans = (ans + tar[i]) % mod;
    std::cout << ans << "\n";
  }

  void main(int c) {
    brute();
  }

  struct {
    template <typename Ty>
    operator Ty() { Ty x; std::cin >> x; return x; }
  } reed;

  ~icecream() {
    int c = reed;
    int t = reed;
    for (int $ = 0; $ < t; $++) main(c);
  }

  icecream() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    std::cin.tie(nullptr)->sync_with_stdio(false);
  }
} icecream;

/*
  int n;
  int tar;
  vi inv;
  vi dep;
  std::vector<vi> e;
  std::vector<vi> f;

  void dfs(int x, int ff) {
    bool foo = true;
    for (auto i : e[x]) {
      if (i == ff) continue;
      dep[i] = dep[x] + 1;
      dfs(i, x);
      if (foo) {
        f[x] = f[i];
        foo = false;
      } else {
        vi nw(n + 1);
        for (int u = 1; u <= n; u++) {
          for (int v = 1; u + v <= n; v++) {
            nw[u + 1] = (nw[u + 1] + 1ll * f[x][u] * f[i][v] % mod * u % mod * inv[u + v]) % mod;
            nw[v + 1] = (nw[v + 1] + 1ll * f[x][u] * f[i][v] % mod * v % mod * inv[u + v]) % mod;
          }
        }
        f[x].swap(nw);
      }
    }
    if (foo) f[x][1] = 1;
  }

  void go(int x, int ff) {
  }

  int qpow(int x, int y) {
    int ret = 1;
    while (y != 0) {
      if ((y & 1) != 0) ret = 1ll * ret * x % mod;
      x = 1ll * x * x % mod;
      y >>= 1;
    }
    return ret;
  }

  void main() {
    n = reed;
    e.resize(n);
    inv.assign(n + 1, 0);
    dep.assign(n, 0);
    f.assign(n, vi(n + 1));
    for (int i = 1; i <= n; i++) inv[i] = qpow(i, mod - 2);
    for (int i = 1; i < n; i++) {
      int u = reed; u--;
      int v = reed; v--;
      e[u].push_back(v);
      e[v].push_back(u);
    }
    dfs(0, 0);
    tar = 0;
    for (int i = 0; i < n; i++) {
      int exp = 0;
      for (int j = 1; j <= n; j++) exp = (exp + 1ll * j * f[i][j] % mod) % mod;
      tar = (tar + exp) % mod;
      std::cout << exp << "<<< \n";
    }
    std::cout << tar << "\n";
  }
*/