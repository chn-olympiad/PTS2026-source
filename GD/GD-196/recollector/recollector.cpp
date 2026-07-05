#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

#define cfor(i, a, b) for (int i = a; i <= b; i++)
#define ofor(i, a, b) for (int i = a; i < b; i++)
#define bfor(i, a, b) for (int i = a; i >= b; i--)
#define mset(a, x) memset(a, x, sizeof(a))
#define lowbit(x) (x & (-x))
const int X = 2e5 + 5;
const int inf = 0x3f3f3f3f;
const int mod = 998244353;

ll qpow(ll x, ll y) {
  ll ret = 1;
  while (y) {
    if (y & 1) (ret *= x) %= mod;
    (x *= x) %= mod;
    y >>= 1;
  }
  return ret;
}

ll inv(ll x) {
  return qpow(x, mod - 2);
}

int C, T, n;
vector<int> to[X];
ll f[X], g[X];
ll ans;

void dp(int u, int fa) {
  ll sumg = 0;
  for (int v: to[u]) {
    if (v == fa) continue;
    dp(v, u);
    (sumg += g[v]) %= mod;
  }
  ll isg = inv(sumg);
  g[u] = 1;
  for (int v: to[u]) {
    if (v == fa) continue;
    f[v] = g[v] * isg % mod;
    (g[u] += f[v] * g[v] % mod) %= mod;
    f[v] = (1 - f[v] + mod) % mod;
  }
  return;
}

void dfs(int u, int fa, ll sum) {
  (sum += f[u]) %= mod;
  (ans += sum) %= mod;
  for (int v: to[u]) {
    if (v == fa) continue;
    dfs(v, u, sum);
  }
  return;
}

int main() {
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  ios::sync_with_stdio(false); cin.tie(nullptr);
  cin >> C >> T;
  while (T--) {
    cin >> n;
    cfor (i, 1, n) {
      to[i].clear();
      f[i] = 0;
      g[i] = 0;
    }
    ans = 0;

    ofor (i, 1, n) {
      int u, v;
      cin >> u >> v;
      to[u].push_back(v);
      to[v].push_back(u);
    }
    dp(1, 0);
    dfs(1, 0, 0);
    cout << ans << "\n";
  }
  return 0;
}