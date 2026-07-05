#include<bits/stdc++.h>

using namespace std;

const int N = 5e3 + 5;
const int M = 505;
const int mod = 998244353;

int c, T, n, siz[N];
vector<int> tree[N];
long long ans, dp[M][M], tmp[M][M], inv[N];
int g[M][M][M];

void dfs(int x, int fa){
  siz[x] = 1;
  g[x][0][0] = 1;
  for(int v : tree[x]){
    if(v != fa){
      dfs(v, x);
      siz[x] += siz[v];
      for(int i = 0; i <= siz[x] - siz[v]; i++){
        for(int j = 0; j <= siz[x] - siz[v]; j++){
          tmp[i][j] = g[x][i][j];
          g[x][i][j] = 0;
        }
      }
      for(int i = 0; i <= siz[x] - siz[v]; i++){
        for(int j = 0; j <= i; j++){
          for(int nw = 1; nw <= siz[v]; nw++){
            g[x][i + nw][j] += 1ll * tmp[i][j] * dp[v][nw] % mod * max(i, 1) % mod * inv[i + nw] % mod;
            if(g[x][i + nw][j] >= mod) g[x][i + nw][j] -= mod;
            if(j == 0){
              g[x][i + nw][nw] += 1ll * tmp[i][0] * dp[v][nw] % mod * max(i, 1) % mod * inv[i + nw] % mod * nw % mod;
              if(g[x][i + nw][nw] >= mod) g[x][i + nw][nw] -= mod;
            }
          }
        }
      }
    }
  }
  for(int i = 0; i <= siz[x]; i++){
    for(int j = 0; j <= i; j++){
      ans += g[x][i][j];
      if(ans >= mod) ans -= mod;
    }
  }
  for(int i = 0; i <= siz[x]; i++){
    for(int j = 0; j <= siz[x]; j++){
      g[x][i][j] = 0;
    }
  }
  g[x][0][0] = 1;
  siz[x] = 1;
  for(int v : tree[x]){
    if(v != fa){
      siz[x] += siz[v];
      for(int i = 0; i <= siz[x] - siz[v]; i++){
        for(int j = 0; j <= siz[x] - siz[v]; j++){
          tmp[i][j] = g[x][i][j];
          g[x][i][j] = 0;
        }
      }
      for(int i = 0; i <= siz[x] - siz[v]; i++){
        for(int j = 0; j <= i; j++){
          for(int nw = 1; nw <= siz[v]; nw++){
            g[x][i + nw][j] += 1ll * tmp[i][j] * dp[v][nw] % mod * max(i, 1) % mod * inv[i + nw] % mod;
            if(g[x][i + nw][j] >= mod) g[x][i + nw][j] -= mod;
            if(j == 0){
              g[x][i + nw][nw] += 1ll * tmp[i][0] * dp[v][nw] % mod * max(i, 1) % mod * inv[i + nw] % mod * nw % mod;
              if(g[x][i + nw][nw] >= mod) g[x][i + nw][nw] -= mod;
            }
          }
        }
      }
    }
  }
  /*if(x == 2){
    cout << g[x][2][1] << '\n';
  }*/
  for(int i = 0; i <= siz[x]; i++){
    dp[x][i + 1] = 0;
  }
  for(int i = 0; i <= siz[x]; i++){
    for(int j = 0; j <= i; j++){
      dp[x][j + 1] += g[x][i][j];
      if(dp[x][j + 1] >= mod) dp[x][j + 1] -= mod;
    }
  }
  /*for(int i = 1; i <= siz[x]; i++){
    cout << x << ' ' << i << ' ' << dp[x][i] << '\n';
  }*/
}

void Solve(){
  cin >> n;
  for(int i = 1, u, v; i < n; i++){
    cin >> u >> v;
    tree[u].push_back(v), tree[v].push_back(u);
  }
  dfs(1, 0);
  cout << ans;
}

int main(){
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  inv[1] = 1;
  for(int i = 2; i <= 5000; i++){
    inv[i] = (mod - mod / i) * inv[mod % i] % mod;
  }
  for(cin >> c >> T; T--; Solve());
  return 0;
}
