#include<bits/stdc++.h>
using namespace std;
#define int long long
// #define DEBUG
#define rep(i, a, b) for(int i = (a) ; i <= (b) ; i++)
void read(int &x){
    int f = 1;
    x = 0;
    char ch = getchar();
    while(ch < '0' || ch > '9') f = (ch == '-' ? -1 : 1), ch = getchar();
    while(ch >= '0' && ch <= '9') x = (x << 1) + (x << 3) + (ch ^ 48), ch = getchar();
    x *= f;
}
const int N = 2e6 + 10;
const int mod = 998244353;
int n;
int fastpow(int a, int b){
    int res = 1;
    while(b){
        if(b & 1) res = res * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return res;
}
int inv_sav[N];
int inv(int x){
    if(x >= N)
        return fastpow(x, mod - 2);
    if(inv_sav[x]) return inv_sav[x];
    return inv_sav[x] = fastpow(x, mod - 2);
}
vector<vector<int>> G;
int dp[5010][5010], mx[5010];
int ans[5010];
int f[5010][5010], g[5010][5010], mxf[5010], mxg[5010];
int H[5010], mxH;
void dfs(int u, int fa){
    vector<int> sons;
    int sum = 0;
    for(auto v : G[u])
        if(v != fa)
            dfs(v, u), sons.emplace_back(v), sum += mx[v];
    rep(i, 0, sons.size()){
        rep(j, 0, sum)
            f[i][j] = g[i][j] = 0;
        mxf[i] = mxg[i] = 0;
    }
    int i = 1;
    f[0][0] = g[0][0] = 1;
    for(auto v : sons){
        rep(j, 1, mx[v]){
            rep(k, 0, mxf[i - 1]){
                f[i][k + j] = (f[i][k + j] + f[i - 1][k] * dp[v][j] % mod) % mod;
                mxf[i] = max(mxf[i], k + j);
            }
        }
        i++;
    }
    i = 1;
    reverse(sons.begin(), sons.end());
    for(auto v : sons){
        rep(j, 1, mx[v]){
            rep(k, 0, mxg[i - 1]){
                g[i][k + j] = (g[i][k + j] + g[i - 1][k] * dp[v][j] % mod) % mod;
                mxg[i] = max(mxg[i], k + j);
            }
        }
        i++;
    }
    reverse(sons.begin(), sons.end());
    i = 1;
    int len = sons.size();
    for(auto v : sons){
        mxH = mxf[i - 1] + mxg[len - i];
        rep(j, 0, mxf[i - 1])
            rep(k, 0, mxg[len - i])
                H[j + k] = (H[j + k] + f[i - 1][j] * g[len - i][k] % mod) % mod;
        int tot = 0;
        rep(j, 1, mx[v]){
            int tmp = 0;
            rep(k, 0, mxH){
                tmp = (tmp + H[k] * (j * inv(j + k) % mod) % mod) % mod;
            }
            dp[u][j + 1] = (dp[u][j + 1] + tmp * dp[v][j] % mod) % mod;
            mx[u] = max(mx[u], j + 1);
            tot = (tot + tmp * dp[v][j] % mod) % mod;
        }
        ans[v] = (ans[v] + 1 - tot + mod) % mod;
        i++;
        rep(j, 0, mxH) H[j] = 0;
        mxH = 0;
    }
    if(len == 0)
        mx[u] = 1, dp[u][1] = 1;
}
void calc(int u, int fa){
    for(auto v : G[u]){
        if(v == fa) continue;
        ans[v] = (ans[v] + ans[u]) % mod;
        calc(v, u);
    }
}
void solve(){
    G.clear();
    read(n);
    rep(i, 0, n){
        rep(j, 0, n)
            dp[i][j] = 0;
        ans[i] = 0;
        mx[i] = 0;
    }
    G.resize(n + 1);
    rep(i, 1, n - 1){
        int u, v;
        read(u), read(v);
        G[u].emplace_back(v);
        G[v].emplace_back(u);
    }
    dfs(1, 0);
    calc(1, 0);
    int sum = 0;
    rep(i, 1, n)
        sum = (sum + ans[i]) % mod;
    printf("%lld\n", sum);
}
signed main(){
    #ifndef DEBUG
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    #endif 
    int c, t;
    read(c), read(t);
    while(t--) 
        solve();
    return 0;
}