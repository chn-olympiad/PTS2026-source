#include <bits/stdc++.h>
#define eb emplace_back
#define sz(x) int((x).size())
#define all(x) (x).begin(), (x).end()

using namespace std;
using LL = long long;

const int N = 5010, P = 998244353;
vector<int> g[N];
int sz[N], ht[N], inv[N];

inline void inc(int &x, int y) {
  x = (x + y >= P ? x + y - P : x + y);
}
inline void dec(int &x, int y) {
  x = (x - y < 0 ? x - y + P : x - y);
}
inline int qpow(int x, int y = P - 2) {
  int ans = 1LL;
  for (; y; y >>= 1LL, x = 1LL * x * x % P) {
    if (y & 1LL) ans = 1LL * ans * x % P;
  }
  return ans;
}

struct frac {
  int x, y;
  frac(int _x = 0, int _y = 1) : x(_x), y(_y) {};
  friend frac operator+(const frac &a, const frac &b) {
    return frac((1LL * a.x * b.y + 1LL * b.x * a.y) % P, 1LL * a.y * b.y % P);
  }
  frac& operator+=(const frac &b) {
    return *this = *this + b;
  }
  friend frac operator-(const frac &a, const frac &b) {
    return frac(((1LL * a.x * b.y - 1LL * b.x * a.y) % P + P) % P, 1LL * a.y * b.y % P);
  }
  frac& operator-=(const frac &b) {
    return *this = *this - b;
  }
  friend frac operator*(const frac &a, const frac &b) {
    return frac(1LL * a.x * b.x % P, 1LL * a.y * b.y % P);
  }
  friend frac operator/(const frac &a, const frac &b) {
    return frac(1LL * a.x * b.y % P, 1LL * a.y * b.x % P);
  }
};

using poly = vector<frac>;
poly f[N];
frac ans;

poly operator*(const poly &a, const poly &b) {
  poly c(sz(a) + sz(b) - 1LL);
  for (int i = 0; i < sz(a); i++) {
    for (int j = 0; j < sz(b); j++) {
      c[i + j] += a[i] * b[j];
    }
  }
  return c;
}

poly div(const poly &a, const poly &b) {
  poly c = a, e(sz(a) - sz(b) + 1);
  for (int i = sz(c) - 1; i >= sz(b) - 1; i--) {
    frac d = c[i] / b.back();
    e[sz(c) - i - 1] = d;
    for (int j = 0; j < sz(b); j++) {
      c[i - j] -= b[sz(b) - j - 1] * d;
    }
  }
  reverse(all(e));
  return e;
}

namespace FloatingMoon {
  void dfs(int u, int p) {
    sz[u] = ht[u] = 1;
    int s = 0;
    vector<frac> F = {frac(1, 1)};
    for (auto v : g[u]) {
      if (v == p) continue;
      dfs(v, u);
      sz[u] += sz[v];
      ht[u] = max(ht[u], ht[v] + 1);
      F = F * f[v];
    }
    if (sz[u] == 1) {
      f[u] = {frac(0, 1), frac(1, 1)};
      return ;
    }
    f[u].assign(ht[u] + 1, frac());
    int deg = sz(g[u]) - (u > 1);
    for (auto v : g[u]) {
      if (v == p) continue;
      auto Fv = div(F, f[v]);
      for (int i = 1; i <= ht[v]; i++) {
        if (!f[v][i].x) continue;
        frac pr, pr2;
        for (int j = 0; j < sz(Fv); j++) {
          pr += frac(i, 1) * f[v][i] * Fv[j] * frac(1, i + j);
          pr2 += frac(j, 1) * f[v][i] * Fv[j] * frac(1, i + j);
        }
        f[u][i + 1] += pr;
        ans += pr2 * frac(sz[v], 1);
      }
    }
  }
  void solve() {
    int n;
    cin >> n;
    for (int i = 1LL; i <= n; i++) {
      g[i].clear();
    }
    inv[1] = 1;
    for (int i = 2; i <= n; i++) {
      inv[i] = 1LL * (P - P / i) * inv[P % i] % P;
    }
    for (int i = 1, u, v; i <= n - 1; i++) {
      cin >> u >> v;
      g[u].eb(v);
      g[v].eb(u);
    }
    ans = frac();
    dfs(1, 0);
    cout << 1LL * ans.x * qpow(ans.y) % P << '\n';
  }
  void main() {
    int c, T;
    cin >> c >> T;
    while (T--) {
      solve();
    }
  }
}

int main() {
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  cin.tie(0)->sync_with_stdio(0);
  FloatingMoon::main();
}