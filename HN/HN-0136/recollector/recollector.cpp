/*
I am sb, I didn't see n <= 5000.

Why RE?

11:30 AC all ex_tests. I think I will get a TLE or MLE but ex_tests are so water. My code has very big time and memory.
Are my code O(n^3) ? I think yes.

I love you CCF! Please give me AC! Don't hack me!
mt19937 help me!

brute force version

ulimit -s 1048576
g++ recollector.cpp -o recollector -O2 -std=c++14
./recollector
*/
#include<bits/stdc++.h>
using namespace std;

const int MAXN = 5005, MOD = 998244353;

int __Case, __T, n, ans, sz[MAXN], dp[MAXN][MAXN], inv[MAXN], len[MAXN], id[MAXN];
vector<int> e[MAXN];
mt19937 rnd(time(0));

int Pow(int a, int b) {
  int ret = 1;
  for(; b; a = 1ll * a * a % MOD, b >>= 1) {
    if(b & 1) {
      ret = 1ll * ret * a % MOD;
    }
  }
  return ret;
}

void dfs(int u, int fa) {
  for(int i = 0; i < int(e[u].size()); ++i) {
    swap(e[u][i], e[u][rnd() % (i + 1)]);
  }
  for(int v : e[u]) {
    if(v != fa) {
      dfs(v, u);
    }
  }
  vector<int> f[MAXN], g[MAXN];
  f[0].resize(1);
  for(int i = 1; i <= n; ++i) {
    dp[u][i] = 0;
  }
  sz[u] = f[0][0] = 1;
  if(int(e[u].size()) - (fa > 0) == 0) {
    dp[u][1] = 1;
  }
  int tot = 0;
  for(int v : e[u]) {
    if(v != fa) {
      id[v] = ++tot;
      f[tot].resize(int(f[tot - 1].size()) + sz[v] + 1);
      for(int i = 0; i < int(f[tot - 1].size()); ++i) {
        for(int j = 1; j <= sz[v]; ++j) {
          f[tot][i + j] = (f[tot][i + j] + 1ll * f[tot - 1][i] * dp[v][j] % MOD) % MOD;
        }
      }
      sz[u] += sz[v];
    }
  }
  sz[u] = 1, g[tot + 1].resize(1), g[tot + 1][0] = 1;
  reverse(e[u].begin(), e[u].end());
  for(int v : e[u]) {
    if(v != fa) {
      g[id[v]].resize(int(g[id[v] + 1].size()) + sz[v] + 1);
      for(int i = 0; i < int(g[id[v] + 1].size()); ++i) {
        for(int j = 1; j <= sz[v]; ++j) {
          g[id[v]][i + j] = (g[id[v]][i + j] + 1ll * g[id[v] + 1][i] * dp[v][j] % MOD) % MOD;
        }
      }
      sz[u] += sz[v];
    }
  }
  reverse(e[u].begin(), e[u].end());
  int qwert = 0;
  for(int v : e[u]) {
    if(v != fa) {
      vector<int> h;
      h.resize(int(f[id[v] - 1].size()) + int(g[id[v] + 1].size()) + 1);
      for(int i = 0; i < int(f[id[v] - 1].size()); ++i) {
        for(int j = 0; j < int(g[id[v] + 1].size()) && i + j < int(h.size()); ++j) {
          h[i + j] = (h[i + j] + 1ll * f[id[v] - 1][i] * g[id[v] + 1][j] % MOD) % MOD;
        }
      }
      for(int i = 1; i <= sz[v]; ++i) {
        int p = 0, q = 0;
        for(int j = 0; j <= min(sz[u] - sz[v], int(h.size()) - 1); ++j) {
          p = (p + 1ll * j * inv[i + j] % MOD * h[j] % MOD * dp[v][i] % MOD) % MOD;
          q = (q + 1ll * i * inv[i + j] % MOD * h[j] % MOD * dp[v][i] % MOD) % MOD;
        }
        dp[u][i + 1] = (dp[u][i + 1] + q) % MOD;
        ans = (ans + 1ll * p * sz[v] % MOD) % MOD;
      }
    }
  }
  //len[u] = 0;
  //cout << u << " dp:: ";
  //for(int i = 1; i <= sz[u]; ++i) {
    //cout << dp[u][i] << " \n"[i == sz[u]];
    //qwert = (qwert + dp[u][i]) % MOD;
    //len[u] = (len[u] + 1ll * dp[u][i] * i % MOD) % MOD;
  //}
  //if(qwert != 1) {
  //  cout << "qwert " << u << "\n";
  //}
  //cout << u << " " << len[u] << "\n";
}

void Solve() {
  cin >> n;
  ans = 0;
  for(int i = 1; i <= n; ++i) {
    e[i].clear();
  }
  for(int i = 1, u, v; i < n; ++i) {
    cin >> u >> v;
    e[u].emplace_back(v);
    e[v].emplace_back(u);
  }
  dfs(1, 0);
  cout << ans << "\n";
}

int main() {
  ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  inv[1] = 1;
  for(int i = 2; i < MAXN; ++i) {
    inv[i] = 1ll * (MOD - MOD / i) * inv[MOD % i] % MOD;
  }
  for(cin >> __Case >> __T; __T--; Solve()) {
  }
  return 0;
}
