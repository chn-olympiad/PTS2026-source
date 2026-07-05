#include<bits/stdc++.h>
#define mms(x) memset(x, 0, sizeof x)
using namespace std;
const int N = 5e3 + 3, mod = 998244353;
int n, pw[N], inv[N], iv[N];
vector<int> t[N];

int qpow(int x, int y = mod - 2){
    int res = 1;
    while(y){
        if(y & 1)res = 1ll * res * x % mod;
        x = 1ll * x * x % mod, y >>= 1;
    }
    return res;
}

int siz[N];
int f[N][N], gp[N][N], gs[N][N], g[N];
int pre[N], suf[N], presiz[N], sufsiz[N];
int ans;
void dfs1(int u, int fa){
    siz[u] = 1;
    int p = 0;
    for(int v: t[u]){
        if(v == fa)continue;
        dfs1(v, u), siz[u] += siz[v];
        pre[v] = p;
        if(p)suf[p] = v;
        p = v;
    }
    for(int v: t[u])
        presiz[v] = siz[v] + presiz[pre[v]];
    reverse(t[u].begin(), t[u].end());
    for(int v: t[u])
        sufsiz[v] = siz[v] + sufsiz[suf[v]];
    reverse(t[u].begin(), t[u].end());
}

void add(int &x, const int &y){
    x = (x + y >= mod) ? x + y - mod : x + y;
}

void dfs2(int u, int fa){
    if(t[u].size() == 1 && (u != 1)){
        f[u][1] = 1;
        return;
    }
    for(int v: t[u]){
        if(v == fa)continue;
        dfs2(v, u);
    }
    gp[0][0] = gs[0][0] = 1;
    for(int v: t[u]){
        if(v == fa)continue;
        for(int i = 1; i <= siz[v]; i++){
            if(!f[v][i])continue;
            for(int j = 0; j <= presiz[pre[v]]; j++)
                add(gp[v][i + j], 1ll * gp[pre[v]][j] * f[v][i] % mod);
        }
    }
    reverse(t[u].begin(), t[u].end());
    for(int v: t[u]){
        if(v == fa)continue;
        for(int i = 1; i <= siz[v]; i++){
            if(!f[v][i])continue;
            for(int j = 0; j <= sufsiz[suf[v]]; j++)
                add(gs[v][i + j], 1ll * gs[suf[v]][j] * f[v][i] % mod);
        }
    }
    reverse(t[u].begin(), t[u].end());
    for(int v: t[u]){
        if(v == fa)continue;
        int mx = presiz[pre[v]] + sufsiz[suf[v]];
        for(int i = 0; i <= mx; i++)g[i] = 0;

        for(int i = 0; i <= presiz[pre[v]]; i++){
            if(!gp[pre[v]][i])continue;
            for(int j = 0; j <= sufsiz[suf[v]]; j++)
                add(g[i + j], 1ll * gp[pre[v]][i] * gs[suf[v]][j] % mod);
        }
        
        int pb = 0;
        for(int i = 0; i <= mx; i++){
            if(!g[i])continue;
            for(int j = 0; j <= siz[v]; j++){
                int val = (1ll * f[v][j] * g[i] % mod * j % mod * iv[i + j] % mod);
                add(f[u][j + 1], val);
                add(pb, val);
            }
        }
        add(ans, (1ll * pb * (siz[u] - 1 - siz[v]) % mod));
    }
}

void solve(){
    ans = 0;
    mms(f), mms(g), mms(gp), mms(gs), mms(pre), mms(suf), mms(presiz), mms(sufsiz);
    for(int i = 1; i <= n; i++)t[i].clear();
    cin >> n;
    for(int i = 1; i < n; i++){
        int u, v;cin >> u >> v;
        t[u].emplace_back(v), t[v].emplace_back(u);
    }

    dfs1(1, 0);
    dfs2(1, 0);
    printf("%d\n", ans);
}

main(){
    pw[0] = 1;
    for(int i = 1; i < N; i++)pw[i] = 1ll * pw[i - 1] * i % mod;
    inv[N - 1] = qpow(pw[N - 1]);
    for(int i = N - 2; ~i; i--)inv[i] = 1ll * inv[i + 1] * (i + 1) % mod;
    for(int i = 1; i < N; i++)iv[i] = 1ll * pw[i - 1] * inv[i] % mod;
    freopen("recollector.in", "r", stdin), freopen("recollector.out", "w", stdout);
    ios::sync_with_stdio(0), cin.tie(0);
    int sid, T;
    cin >> sid >> T;
    while(T--)solve();
} 