#include <bits/stdc++.h>

using namespace std;
using ll = long long;

const int MAXN = 5005, Mod = 998244353;

vector<int> e[MAXN];
int subtask, T, n, sz[MAXN], maxdep[MAXN];
ll ans, f[MAXN][MAXN], t[MAXN], plen[MAXN][MAXN], inv[MAXN] = {-1, 1}; // 节点 u 重链长度为 i 的概率

ll qpow(int x, int k = Mod - 2) {
  ll ret = 1;
  for (; k; k >>= 1, (x *= x) %= Mod) {
    if (k & 1) (ret *= x) %= Mod; 
  }
  return ret;
}

void dfs(int x, int fx) {
  maxdep[x] = sz[x] = 0;
  for (auto y : e[x]) {
    if (y != fx) {
      dfs(y, x), sz[x] += sz[y], maxdep[x] = max(maxdep[x], maxdep[y]);
    }
  }
  for (auto y : e[x]) {
    if (y == fx) continue;
    int szx = 0;
    f[x][0] = 1;
    for (auto u : e[x]) {
      if (u == fx || u == y) continue;
      int nsz = szx + maxdep[u];
      for (int i = szx; i >= 0; i--) {
        if (!f[x][i]) continue;
        for (int j = 1; j <= maxdep[u]; j++) {
          (t[i + j] += f[x][i] * plen[u][j]) %= Mod;
        }
      }
      szx = nsz;
      for (int i = 0; i <= szx; i++) {
        f[x][i] = t[i], t[i] = 0;
      }
    }
    for (int i = 0; i <= szx; i++) {
      if (!f[x][i]) continue;
      for (int j = 1; j <= maxdep[y]; j++) {
        ll p = (__int128)inv[i + j] * (f[x][i] * plen[y][j]) % Mod;
        (plen[x][j + 1] += p * j) %= Mod;
        (ans += sz[y] * p % Mod * i) %= Mod;
        //cout << "(" << x << ", " << y << ") " << i << ' ' << j << ' ' << p * i % Mod << '\n';
      }
      f[x][i] = 0;
    }
  }
  sz[x]++, maxdep[x]++;
  if (sz[x] == 1) plen[x][1] = 1;
  /*cout << "x: " << x << ' ' << sz[x] << " | ";
  for (int i = 0; i <= sz[x]; i++) {
    cout << plen[x][i] << ' ';
  }
  cout << '\n';
  cout << "---------------\n\n";*/
}

void Solve() {
  cin >> n, ans = 0;
  for (int i = 2; i <= n; i++) {
    inv[i] = (Mod - Mod / i) * inv[Mod % i] % Mod;
  }
  for (int i = 1, u, v; i < n; i++) {
    cin >> u >> v;//, u = 1, v = i + 1;
    e[u].push_back(v), e[v].push_back(u);
  }
  dfs(1, 0), cout << (ans + Mod) % Mod << '\n';
  for (int i = 1; i <= n; i++) {
    e[i].clear();
    for (int j = 0; j <= sz[i]; j++) {
      plen[i][j] = 0;
    }
  }
}

int main() {
  //freopen("recollector.in", "r", stdin);
  //freopen("recollector.out", "w", stdout);
  ios::sync_with_stdio(0), cin.tie(0);
  for (cin >> subtask >> T; T--; ) {
    Solve();
  }
  return 0;
}