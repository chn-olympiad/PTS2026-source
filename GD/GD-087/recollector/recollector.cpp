#include <bits/stdc++.h>
using namespace std;
#ifdef LOCAL
#define debug(...) fprintf(stderr, ##__VA_ARGS__)
#else
#define debug(...) void(0)
#define endl "\n"
#endif
using LL = long long;
int cid;
template <unsigned umod>
struct modint {
  static constexpr int mod = umod;
  unsigned v;
  modint() = default;
  template <class T> modint(const T& y) : v((unsigned)(y % mod + (is_signed<T>() && y < 0 ? mod : 0))) {}
  modint& operator+=(const modint& rhs) { v += rhs.v; if (v >= umod) v -= umod; return *this; }
  modint& operator-=(const modint& rhs) { v -= rhs.v; if (v >= umod) v += umod; return *this; }
  modint& operator*=(const modint& rhs) { v = (unsigned)(1ull * v * rhs.v % umod); return *this; }
  friend modint operator+(modint lhs, const modint& rhs) { return lhs += rhs; }
  friend modint operator-(modint lhs, const modint& rhs) { return lhs -= rhs; }
  friend modint operator*(modint lhs, const modint& rhs) { return lhs *= rhs; }
  friend int raw(const modint& self) { return self.v; }
  friend ostream& operator<<(ostream& os, const modint& self) { return os << raw(self); }
  friend modint qpow(modint a, LL b) {
    modint r = 1;
    while (b) {
      if (b & 1) r *= a;
      if (b >>= 1) a *= a;
    }
    return r;
  }
  explicit operator bool() const { return v != 0; }
};
using mint = modint<998244353>;
constexpr int N = 5010;
template <class T> using pqueue = priority_queue<T, vector<T>, greater<>>;
int n, siz[N];
basic_string<int> tr[N];
vector<mint> f[N];
mint ans, inv[N << 1];
vector<mint> conv(const vector<mint> &lhs, const vector<mint> &rhs) {
  if (lhs.empty() || rhs.empty()) return {};
  vector<mint> res(lhs.size() + rhs.size() - 1);
  for (int i = 0; i < (int)lhs.size(); i++) {
    for (int j = 0; j < (int)rhs.size(); j++) {
      res[i + j] += lhs[i] * rhs[j];
    }
  }
  return res;
}
vector<mint> divide(vector<mint> lhs, const vector<mint>& rhs) {
  vector<mint> res(lhs.size() - rhs.size() + 1);
  auto iv = qpow(rhs.back(), mint::mod - 2);
  for (int i = (int)res.size(); i--; ) {
    auto v = res[i] = lhs[i + (int)rhs.size() - 1] * iv;
    for (int j = 0; j < (int)rhs.size(); j++) lhs[i + j] -= v * rhs[j];
  }
#ifdef LOCAL
  // assert lhs all 0
  for (int i = 0; i < (int)lhs.size(); i++) assert(!lhs[i]);
#endif
  return res;
}
void dfs(int u, int fa) {
  siz[u] = 1;
  if ((int)tr[u].size() == (fa != 0)) {
    f[u] = {1};
    return ;
  }
  int mx = 0, vs = 0;
  vector<mint> prod = {1};
  for (int v : tr[u]) if (v != fa) dfs(v, u), siz[u] += siz[v], mx = max(mx, (int)f[v].size()), prod = conv(prod, f[v]), ++vs;
  f[u].assign(mx + 1, 0);
  for (int v : tr[u]) if (v != fa) {
    auto lhs = f[v];
    auto rhs = divide(prod, lhs);
    auto w = siz[u] - 1 - siz[v];
    for (int l = 0; l < (int)lhs.size(); l++) {
      for (int s = 0; s < (int)rhs.size(); s++) {
        auto pro = inv[l + s + vs] * (l + 1) * lhs[l] * rhs[s];
        ans += pro * w;
        f[u][l + 1] += pro;
      }
    }
  }
  debug("f[%d]: ",  u);
  for (int i = 0; i < (int)f[u].size(); i++) debug("%d ", raw(f[u][i])); debug("\n");
}
int mian() {
  cin >> n;
  for (int i = 1; i <= n; i++) tr[i].clear();
  for (int i = 1, u, v; i < n; i++) cin >> u >> v, tr[u] += v, tr[v] += u;
  ans = 0;
  dfs(1, 0);
  cout << ans << endl;
  return 0;
}
int main() {
#ifndef LOCAL
  cin.tie(nullptr)->sync_with_stdio(false);
#ifndef NF
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
#endif
#endif
  inv[1] = 1;
  for (int i = 2; i < N << 1; i++) inv[i] = -mint::mod / i * inv[mint::mod % i];
  int t;
  cin >> cid >> t;
  while (t--) mian();
  return 0;
}
