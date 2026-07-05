#include <bits/stdc++.h>

using namespace std;

#define il inline
#define fi first
#define se second
#define mkp make_pair
#define eb emplace_back
#define ssz(x) ((signed)((x).size()))
#define beg2ed(x) x.begin(), x.end()
#define For(i, j, k) for (int i = (j); i <= (k); i++)
#define ForDown(i, j, k) for (int i = (j); i >= (k); i--)

namespace {

using ll = long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

template <typename T> il void cmin(T &x, const T &y) { x = min(x, y); }
template <typename T> il void cmax(T &x, const T &y) { x = max(x, y); }

il ll qpow(ll x, ll y, ll mod) {
  ll Ans = 1;
  x %= mod;
  while (y) {
    if (y & 1)
      (Ans *= x) %= mod;
    (x *= x) %= mod, y >>= 1;
  }
  return Ans;
}

constexpr int MAXN = 5005, mod = 998244353;

int tid, Tc, n, sz[MAXN], f[MAXN][MAXN], g[2][MAXN], h[2][MAXN], mxlen[MAXN];
ll Ans, Inv[MAXN];
vector<int> T[MAXN];

void dfs(int x, int pre) {
  sz[x] = mxlen[x] = 1;
  for (int v : T[x]) {
    assert(v != pre);
    T[v].erase(find(beg2ed(T[v]), x)), dfs(v, x), sz[x] += sz[v], cmax(mxlen[x], mxlen[v] + 1);
  }
  memset(g[0], 0, (n + 1) * sizeof(int));
  g[0][0] = 1;
  int L = 0, o = 0;
  for (int v : T[x]) {
    memset(g[o ^ 1], 0, (n + 1) * sizeof(int));
    For(i, 0, L) {
      ll val = g[o][i];
      For(j, 1, mxlen[v])
        g[o ^ 1][i + j] = (g[o ^ 1][i + j] + val * f[v][j]) % mod;
    }
    L += mxlen[v], o ^= 1;
  }
  // For(i, 0, L)
  //   cerr << "> " << x << ' ' << i << ' ' << g[o][i] << '\n';
  for (int v : T[x]) {
    int p = 1;
    while (p <= mxlen[v] && !f[v][p])
      p++;
    assert(p <= mxlen[v]);
    ll inv = qpow(f[v][p], mod - 2, mod);
    memcpy(h[0], g[o], (n + 1) * sizeof(int));
    memset(h[1], 0, (n + 1) * sizeof(int));
    For(i, p, L - mxlen[v] + p) {
      h[1][i - p] = h[0][i] * inv % mod;
      ll tmp = mod - h[1][i - p];
      For(j, p + 1, mxlen[v])
        h[0][i - p + j] = (h[0][i - p + j] + tmp * f[v][j]) % mod;
    }
    For(i, p, mxlen[v]) {
      ll val = f[v][i];
      For(j, 0, L - mxlen[v]) {
        ll P = (val * h[1][j] % mod) * (i * Inv[i + j] % mod) % mod;
        (f[x][i + 1] += P) >= mod ? (f[x][i + 1] -= mod) : 0;
        (Ans += P * (sz[x] - sz[v] - 1)) %= mod;
      }
    }
  }
  if (T[x].empty()) f[x][1] = 1;
  // For(i, 1, mxlen[x])
  //   cerr << x << ' ' << i << ' ' << f[x][i] << '\n';
}

void Main() {
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  Inv[1] = 1;
  For(i, 2, MAXN - 5) Inv[i] = Inv[mod % i] * (mod - mod / i) % mod;
  cin >> tid >> Tc;
  while (Tc--) {
    cin >> n;
    Ans = 0;
    For(i, 1, n) T[i].clear();
    For(i, 1, n - 1) {
      int u, v;
      cin >> u >> v, T[u].eb(v), T[v].eb(u);
    }
    memset(f, 0, sizeof f);
    dfs(1, 0);
    cout << Ans << '\n';
  }
}

}

int main() { return Main(), 0; }