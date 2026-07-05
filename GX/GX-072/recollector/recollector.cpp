#include<bits/stdc++.h>
using namespace std;
const int N = 5e3+5;
#define ll long long
int TEST;
namespace tianyu{
    const int P = 998244353;
    int qpow(int a, int b){
        int res = 1;
        while (b){
            if (b & 1) res = 1ll * res * a % P;
            a = 1ll * a * a % P;
            b >>= 1;
        }
        return res;
    }
    int n, inv[N];
    vector<int> G[N];
    void qwq(){
        for (int i = 1;i <= 5e3;i++) inv[i] = qpow(i, P - 2);
    }
    int dp[N][N], len[N], siz[N], dep[N];
    int f[N], g[N], h[N], F[N];
    void dfs(int u, int fa){
        siz[u] = 1;
        if (G[u].size() == 1 && fa){
            len[u] = 1;
            dp[u][1] = 1;
            return;
        }
        int su = 0;
        len[u] = 0;
        for (int v : G[u]){
            if (v == fa) continue;
            dep[v] = dep[u] + 1;
            dfs(v, u);
            len[u] = max(len[u], len[v] + 1);
            siz[u] += siz[v];
        }
        for (int i = 0;i <= len[u];i++) dp[u][i] = 0;
        f[0] = 1;
        for (int i = 0;i <= n;i++) g[i] = 0;
        for (int v : G[u]){
            if (v == fa) continue;
            for (int i = 1;i <= len[v];i++){
                for (int j = 0;j <= su;j++){
                    g[j + i] = (g[j + i] + 1ll * f[j] * dp[v][i] % P) % P;
                }
            }
            su += len[v];
            for (int i = 0;i <= su;i++) f[i] = g[i], g[i] = 0;
        }
        for (int v : G[u]){
            if (v == fa) continue;
            int t = 1;
            while (!dp[v][t]) ++t;
            int tmp = qpow(dp[v][t], P - 2);
            for (int i = t;i <= su - len[v] + t;i++) g[i] = f[i];
            for (int i = 0;i <= su - len[v];i++){
                F[i] = 1ll * g[i + t] * tmp % P;
                for (int j = i + t + 1;j <= min(su - len[v] + t, i + len[v]);j++){
                    g[j] = (g[j] - 1ll * F[i] * dp[v][j - i] % P) % P;
                }
            }
            for (int i = 1;i <= len[v];i++){
                for (int j = 0;j <= su - len[v];j++){
                    dp[u][i + 1] = (dp[u][i + 1] + 1ll * F[j] * dp[v][i] % P * i % P * inv[i + j] % P) % P;
                    h[v] = (h[v] + 1ll * F[j] * dp[v][i] % P * i % P * inv[i + j] % P) % P;
                }
            }
        }
    }
    void awa(){
        cin >> n;
        for (int i = 1;i <= n;i++) G[i].clear(), h[i] = 0;
        for (int i = 1;i < n;i++){
            int u, v;
            cin >> u >> v;
            G[u].emplace_back(v);
            G[v].emplace_back(u);
        }
        dfs(1, 0);
        int ans = 0;
        for (int i = 2;i <= n;i++) ans = (ans + 1ll * (1 + P - h[i]) % P * siz[i] % P) % P;
        cout << ans << '\n';
    }
}
signed main(){
    cin.tie(0)->sync_with_stdio(false);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int T = 1;
    cin >> TEST >> T;
    tianyu::qwq();
    while (T--) tianyu::awa();
    return 0;
}
/*
10:34
AC!!!!!!!!!!!!!!!!!!!!!
zhe jiu shi celeste dai gei wo de zi xin
Oreo is godddddd
very delicious
wo han jia zuo ye hai mei xie wan
/ll
Celeste,qi dong!!(x)
neng jin sheng dui ma????
wei sha ti mu ming shi recollector a???
rererererecolllllllllllector
sasalele
sa sa lei lei
sheng xuan lian kao 2026 D1T1 < noip 2025 T2
this problem is blueeeeeeee

      ↘
  →→→↗ ↘
--------↘
         ↘        →→→→→→→→↘
          ↘      ↗         ↘
           ↘→→→→↗           ↘
         ----------         ------------

ultra!!!!!!
*/