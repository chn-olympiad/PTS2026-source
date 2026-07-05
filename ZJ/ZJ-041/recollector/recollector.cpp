#include<bits/stdc++.h>
using namespace std;
namespace ZJ041 {
  #define getchar getchar_unlocked
  template<typename T>
  void _read(T&x) {
    char ch = getchar(); bool t = 0;
    while(ch < '0' || '9' < ch) {
      if(ch == '-') t = 1;
      ch = getchar();
    }
    x = 0;
    while('0' <= ch && ch <= '9') {
      x = x * 10 + (ch ^ 48);
      ch = getchar();
    }
    if(t) x = -x;
  }
  void read() {}
  template<typename T, typename...T2>
  void read(T&x, T2&...oth) {
    _read(x), read(oth...);
  }
  #undef getchar
  #define Cout cout <<
  #define Endl << '\n'
  #define W << ' ' <<
  const int N = 5e3 + 3;
  const int mod = 998244353;
  int poww(int x, int y) {
    int r = 1;
    for(; y; x = x * 1ll * x % mod, y >>= 1)
      if(y & 1) r = r * 1ll * x % mod;
    return r;
  }
  bool vis[N]; int Inv[N];
  int inv(int x) {
    if(x < N) {
      if(vis[x]) return Inv[x];
      vis[x] = 1;
      return Inv[x] = poww(x, mod - 2);
    }
    return poww(x, mod - 2);
  }
  vector<int> e[N];
  int fa[N], siz[N], szs[2][N], vv[N];
  int f[N][N], g[N], v[2][N][N], invg[N], ans, md[N];
  void dfs(int x) {
    siz[x] = 1, md[x] = 1;

    int sg = 1, sz = 1;
    for(auto i : e[x]) {
      if(i == fa[x]) continue;
      fa[i] = x, dfs(i), siz[x] += siz[i], sz += md[i];
      md[x] = max(md[x], md[i] + 1);
      sg = sg * 1ll * invg[i] % mod;
    }

    sort(e[x].begin(), e[x].end(), [&](int x, int y) {
      return md[x] < md[y];      
    });

    int c = 0;
    sz = 1, szs[0][c] = v[0][c][1] = 1;
    for(auto i : e[x]) {
      if(i == fa[x]) continue;
      szs[0][++c] = sz + md[i];
      for(int k = 1; k <= sz + md[i]; k++)
        v[0][c][k] = 0;
      for(int k = sz; k >= 1; k--)
        for(int j = 1; j <= md[i]; j++)
          (v[0][c][k + j] += f[i][j] * 1ll * v[0][c - 1][k] % mod) %= mod;
      sz += md[i];
    } c = 0;
    sz = 1, v[1][c][1] = 1;
    reverse(e[x].begin(), e[x].end());
    for(auto i : e[x]) {
      if(i == fa[x]) continue;
      szs[1][++c] = sz + md[i];
      for(int k = 1; k <= sz + md[i]; k++)
        v[1][c][k] = 0;
      for(int k = sz; k >= 1; k--)
        for(int j = 1; j <= md[i]; j++)
          (v[1][c][k + j] += f[i][j] * 1ll * v[1][c - 1][k] % mod) %= mod;
      sz += md[i];
    }

    for(int i = 1; i <= md[x]; i++)
      f[x][i] = 0;
    c = 0;
    for(auto i : e[x]) {
      if(i == fa[x]) continue;
      ++c;
      int p = e[x].size() + 1 - c;
      int m = szs[1][c - 1] + szs[0][p - 1];
      for(int j = 0; j <= m; j++)
        vv[j] = 0;
      for(int j = 0; j <= m; j++)
        for(int k = 0; k <= szs[1][c - 1]; k++)
          (vv[j] += v[1][c - 1][k] * 1ll * v[0][p - 1][j - k] % mod) %= mod;
      for(int j = 1; j <= md[i]; j++) {
        for(int k = 0; k <= m; k++) {
          int r = vv[k] * 1ll * f[i][j] % mod * sg % mod * j % mod * inv(k + j) % mod;
          (f[x][j + 1] += r) %= mod;
          (ans += r * 1ll * (siz[x] - siz[i] - 1) % mod) %= mod;
        }
      }
    }

    if(siz[x] == 1) f[x][1] = 1;

    g[x] = 0;
    for(int i = 1; i <= md[x]; i++)
      (g[x] += f[x][i]) %= mod;
    invg[x] = inv(g[x]);
    for(int i = 1; i <= md[x]; i++)
      f[x][i] = f[x][i] * 1ll * invg[x] % mod;
    g[x] = invg[x] = 1;
  }
  int main() {
    int cc, T; read(cc, T);
    while(T--) {
      int n; read(n);
      for(int i = 1; i < n; i++) {
        int u, v; read(u, v);
        e[u].push_back(v);
        e[v].push_back(u);
      }
      ans = 0;
      dfs(1);
      Cout ans Endl;
      for(int i = 1; i <= n; i++)
        e[i].clear();
    }
    return 0;
  }
}
#ifdef LOCAL
signed main(int argc, char*argv[]) {
  if(argc >= 3) {
    freopen(argv[1], "r", stdin);
    freopen(argv[2], "w", stdout);
  }
  ZJ041 :: main();
  return 0;
}
#else
signed main() {
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  ZJ041 :: main();
  return 0;
}
#endif
/*
g++ recollector.cpp -o o -std=gnu++14 -O2 -static -DLOCAL -Wall
*/
/*
#include<bits/stdc++.h>
using namespace std;
namespace ZJ041 {
  #define getchar getchar_unlocked
  template<typename T>
  void _read(T&x) {
    char ch = getchar(); bool t = 0;
    while(ch < '0' || '9' < ch) {
      if(ch == '-') t = 1;
      ch = getchar();
    }
    x = 0;
    while('0' <= ch && ch <= '9') {
      x = x * 10 + (ch ^ 48);
      ch = getchar();
    }
    if(t) x = -x;
  }
  void read() {}
  template<typename T, typename...T2>
  void read(T&x, T2&...oth) {
    _read(x), read(oth...);
  }
  #undef getchar
  #define Cout cout <<
  #define Endl << '\n'
  #define W << ' ' <<
  const int N = 5e3 + 3;
  const int mod = 998244353;
  int poww(int x, int y) {
    int r = 1;
    for(; y; x = x * 1ll * x % mod, y >>= 1)
      if(y & 1) r = r * 1ll * x % mod;
    return r;
  }
  int inv(int x) {x %= mod; if(x == 0) return 1; return poww(x, mod - 2);}
  vector<int> e[N];
  int fa[N], siz[N];
  int t[N][N];
  int f[N][N], v[N][N], g[N], invg[N], sum[N][N], ans[N], md[N];
  void dfs(int x) {
    siz[x] = 1, md[x] = 1;

    int sg = 1, sa = 0, sz = 1;
    for(auto i : e[x]) {
      if(i == fa[x]) continue;
      fa[i] = x, dfs(i), sz += md[i];
      siz[x] += siz[i];
      md[x] = max(md[x], md[i] + 1);
      sg = sg * 1ll * g[i] % mod;
    }

    for(auto i : e[x]) {
      if(i == fa[x]) continue;
      int og = sg * 1ll * invg[i] % mod;
      int is = og * 1ll * ans[i] % mod;
      (sa += is) %= mod;
    }

    g[x] = 0, ans[x] = 0;
    for(int i = 1; i <= md[x]; i++)
      f[x][i] = sum[x][i] = 0;
    for(int i = 1; i <= sz; i++)
      v[x][i] = 0;
    sz = 1, v[x][1] = 1;
    for(auto i : e[x]) {
      if(i == fa[x]) continue;
      int og = sg * 1ll * invg[i] % mod;
      for(int k = sz; k >= 1; k--) {
        for(int j = 1; j <= md[i]; j++) {
          (v[x][k + j] += f[i][j] * 1ll * v[x][k] % mod * og % mod) %= mod;
          v[x][k] = 0;
        }
      }
      sz += md[i];
    }
    sz = 1;
    for(auto i : e[x]) {
      if(i == fa[x]) continue;
      int og = sg * 1ll * invg[i] % mod;
      for(int j = 1; j <= md[i]; j++) {
        int cf = j * 1ll * f[i][j] % mod;
        int cg = cf * 1ll * og % mod;
      }
      sz += md[i];
    }

    if(siz[x] == 1) f[x][1] = 1;

    for(int i = 1; i <= md[x]; i++)
      (g[x] += f[x][i]) %= mod,
      (ans[x] += sum[x][i]) %= mod;
    invg[x] = inv(g[x]);
  }
  int main() {
    // Cout 549034400 * 1ll * 20 % mod Endl;
    Cout 117 * 1ll * inv(20) % mod Endl;
    int cc, T; read(cc, T);
    while(T--) {
      int n; read(n);
      for(int i = 1; i < n; i++) {
        int u, v; read(u, v);
        e[u].push_back(v);
        e[v].push_back(u);
      }
      dfs(1);
      Cout ans[1] W g[1] Endl;
      Cout ans[1] * 1ll * invg[1] % mod Endl;
      for(int i = 1; i <= n; i++)
        e[i].clear();
    }
    return 0;
  }
}
#ifdef LOCAL
signed main(int argc, char*argv[]) {
  if(argc >= 3) {
    freopen(argv[1], "r", stdin);
    freopen(argv[2], "w", stdout);
  }
  ZJ041 :: main();
  return 0;
}
#else
signed main() {
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  ZJ041 :: main();
  return 0;
}
#endif
g++ recollector.cpp -o o -std=gnu++14 -O2 -static -DLOCAL -Wall
*/