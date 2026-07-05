#include<bits/stdc++.h>
using namespace std;
const int N = 5e3 + 5 , mod = 998244353;
struct Edge{
    int n , v;
}edge[N << 1];
int head[N] , eid , n;
void eadd(int u , int v) {
    edge[++ eid].n = head[u] , edge[head[u] = eid].v = v;
}
long long qpow(long long x , long long y) {
    long long ans = 1;
    for(; y ; x = (x * x) % mod , y >>= 1) {
        if(y & 1) ans = (ans * x) % mod;
    }
    return ans;
}
int sz[N];
bool vis[N][N];
long long dp[N][N] , f[N][N] , sum[N][N] , dp2[N] , an;
vector<int>ls[N];
void dfs(int u , int fa) {
    sz[u] = 1;
    for(int i = head[u] ; i ; i = edge[i].n) {
        int v = edge[i].v;
        if(v == fa) continue;
        dfs(v , u);
        for(int j = 0 ; j < ls[v].size() ; j ++) if(!vis[u][ls[v][j] + 1]) vis[u][ls[v][j] + 1] = 1 , ls[u].push_back(ls[v][j] + 1);
        sz[u] += sz[v];
    }
    if(sz[u] == 1) {
        ls[u].push_back(1);
        dp[u][1] = 1;
        return;
    }
    int p = 0;
    for(int i = head[u] ; i ; i = edge[i].n) {
        int v = edge[i].v;
        if(v == fa) continue;
        p ++;
        for(int j = n ; j > 0 ; j --) {
            for(int k = 0 ; k < ls[v].size() ; k ++) {
                int w = ls[v][k];
                if(w > j || f[u][j - w] == -1 || sum[u][j - w] + 1 != p) continue;
                if(f[u][j] == -1) f[u][j] = 0;
                f[u][j] += (f[u][j - w] * dp[v][w]) % mod;
                f[u][j] %= mod;
                sum[u][j] = sum[u][j - w] + 1;
            }
        }
    }
    long long inv = 0;
    for(int i = 1 ; i <= n ; i ++) {
        if((~f[u][i]) && sum[u][i] == p) inv += qpow((i * f[u][i]) % mod , mod - 2) , inv %= mod;
    }
    for(int i = head[u] ; i ; i = edge[i].n) {
        int v = edge[i].v;
        if(v == fa) continue;
        for(int j = 0 ; j < ls[v].size() ; j ++) {
            int w = ls[v][j];
            long long c = (((w * dp[v][w]) % mod) * inv) % mod;
            dp[u][w + 1] += c , dp[u][w + 1] %= mod;
            dp2[v] += (1ll - c + mod) % mod , dp2[v] %= mod;
        }
    }
}
long long sta[N] , top , ans , g[N];
void dfs2(int u , int fa) {
    for(int i = 1 ; i <= n ; i ++) g[i] = 0;
    g[0] = 1;
    for(int i = 1 ; i <= top ; i ++) {
        long long c = (1ll - sta[i] + mod) % mod;
        for(int j = top ; j > 0 ; j --) {
            g[j] = (g[j] * c) % mod;
            g[j] += (g[j - 1] * sta[i]) % mod;
            g[j] %= mod;
        }
        g[0] = (g[0] * c) % mod;
    }
    for(int i = 1 ; i <= top ; i ++) {
        ans += (i * g[i]) % mod;
        ans %= mod;
    }
    //cout << u << ' ' << now << '\n';
    for(int i = head[u] ; i ; i = edge[i].n) {
        int v = edge[i].v;
        if(v == fa) continue;
        if(dp2[v]) sta[++ top] = dp2[v];
        dfs2(v , u);
        if(dp2[v]) top --;
    }
}
void solve() {
    cin >> n;
    memset(head , 0 , sizeof(head));
    for(int i = 1 ; i <= n ; i++) {
        ls[i].clear();
        f[i][0] = 1 , dp2[i] = 0;
        for(int j = 1 ; j <= n ; j ++) dp[i][j] = sum[i][j] = vis[i][j] = 0 , f[i][j] = -1;
    }
    ans = eid = 0;
    for(int i = 1 ; i < n ; i ++) {
        int u , v;
        cin >> u >> v;
        eadd(u , v) , eadd(v , u);
    }
    dfs(1 , 0);
    dfs2(1 , 0);
    cout << ans << '\n';
}
int main() {
    ios::sync_with_stdio(0) , cin.tie(0) , cout.tie(0);
    freopen("recollector.in" , "r" , stdin);
    freopen("recollector.out" , "w" , stdout);
    int c , t;
    cin >> c >> t;
    while(t --) solve();
    return 0;
}
