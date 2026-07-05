#include<bits/stdc++.h>
using namespace std;
const int mod = 998244353;
int c, T, n;
vector<int> t[5005], son[5005];
int dep[5005], sz[5005];
int dp[5005][5005];
int f[5005], len;
int g[5005];
int inv[5005];
void add(int &x, int y){
    x += y;
    if(x >= mod)x -= mod;
}
void add(int id){
    for(int i = 0; i <= len+sz[id]; i++)g[i] = 0;
    for(int i = 0; i <= len; i++){
        for(int j = 1; j <= sz[id]; j++){
            add(g[i+j], 1ll * f[i] * dp[id][j] % mod);
        }
    }
    len += sz[id];
    for(int i = 0; i <= len; i++)f[i] = g[i];
}
int qpow(int x, int y){
    int ans = 1;
    while(y){
        if(y&1)ans = 1ll * ans * x % mod;
        y >>= 1;
        x = 1ll * x * x % mod;
    }
    return ans;
}
void del(int id){
    int st = 0;
    while(!dp[id][st])st++;
    int Inv = qpow(dp[id][st], mod-2);
    for(int i = 0; i <= len-sz[id]; i++){
        f[i] = 1ll * f[i+st] * Inv % mod;
        for(int j = i+st+1; j <= len && j-i <= sz[id]; j++){
            add(f[j], mod-1ll*f[i]*dp[id][j-i]%mod);
        }
    }
    len -= sz[id];
}
int ans = 0;
void dfs(int now){
    sz[now] = 1;
    for(auto to : t[now]){
        if(!dep[to]){
            dep[to] = dep[now] + 1;
            dfs(to);
            sz[now] += sz[to];
            son[now].emplace_back(to);
        }
    }
    if(!son[now].size()){
        dp[now][1] = 1;
        return;
    }
    len = 0, f[0] = 1;
    for(auto to : son[now])add(to);
    for(auto to : son[now]){
        del(to);
        for(int i = 0; i <= len; i++){
            for(int j = 1; j <= sz[to]; j++){
                int v = 1ll*f[i]*dp[to][j]%mod*inv[i+j]%mod;
                add(dp[now][j+1], 1ll*v*j%mod);
                add(ans, 1ll*v*i*sz[to]%mod);
            }
        }
        add(to);
    }
}
signed main(){
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    inv[1] = 1;
    for(int i = 2; i <= 5e3; i++){
        inv[i] = mod - 1ll * (mod / i) * inv[mod % i] % mod;
    }
    cin >> c >> T;
    while(T--){
        cin >> n;
        for(int i = 1; i < n; i++){
            int u, v;
            cin >> u >> v;
            t[u].emplace_back(v);
            t[v].emplace_back(u);
        }
        dep[1] = 1;
        ans = 0;
        dfs(1);
        cout << ans << "\n";
        for(int i = 1; i <= n; i++){
            dep[i] = 0;
            t[i].clear(), son[i].clear();
            for(int j = 1; j <= sz[i]; j++)dp[i][j] = 0;
        }
    }
    return 0;
}