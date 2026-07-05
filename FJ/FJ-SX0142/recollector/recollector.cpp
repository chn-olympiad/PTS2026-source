#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod = 998244353;
void exgcd(int a, int b, int& x, int& y){
    if(!b) x = 1, y = 0;
    else exgcd(b, a % b, y, x), y -= a / b * x;
}
int inv(int a){
    int x, y; exgcd(a, mod, x, y);
    return (x % mod + mod) % mod;
}
int n, siz[5005], d[5005], f[5005], ans;
vector<int> e[5005], p[5005], lf[5005];
void init(int u){
    siz[u] = 1;
    for(int v: e[u]) if(v != f[u])
        d[v] = d[u] + 1, f[v] = u, init(v), siz[u] += siz[v], p[u].push_back(v);
    ans = (ans + siz[u] - 1) % mod;
}
int fk[5005][5005], k[5005], tk[5005];
void dfs(int u){
    if(p[u].size() == 1){
        k[u] = 1; lf[u].push_back(u); return;
    }
    for(int v: p[u]) if(v) dfs(v);
    for(int i = 0; i < p[u].size(); i++) memset(fk[i], 0, sizeof fk[i]);
    fk[0][0] = 1;
    for(int i = 1; i < p[u].size(); i++) for(int j = i - 1; j >= 0; j--){
        memcpy(fk[i], fk[j], sizeof fk[j]); memset(fk[j], 0, sizeof fk[j]);
        for(int tl: lf[p[u][i]]) for(int t = d[tl] - d[u]; t <= n; t++)
            fk[j][t] = (fk[j][t] + 1ll * k[tl] * fk[i][t - (d[tl] - d[u])]) % mod;
    }
    memset(tk, 0, sizeof tk);
    for(int i = 1; i < p[u].size(); i++) for(int tl: lf[p[u][i]]){
        int ts = 0, tm = 1ll * (d[tl] - d[u]) * k[tl] % mod;
        for(int t = d[tl] - d[u]; t <= n; t++)
            ts = (ts + 1ll * fk[i][t - (d[tl] - d[u])] * inv(t)) % mod;
        tk[i] = (tk[i] + 1ll * ts * tm) % mod;
    }
    int sum = 0;
    for(int i = 1; i < p[u].size(); i++)
        sum = (sum + 1ll * siz[p[u][i]] * tk[i]) % mod;
    // cerr << u << ' ' << sum << '\n';
    // for(int i = 1; i < p[u].size(); i++) cerr << tk[i] << '\n';
    ans = (ans - sum + mod) % mod;
    for(int i = 1; i < p[u].size(); i++) for(int tl: lf[p[u][i]])
        k[tl] = 1ll * k[tl] * tk[i] % mod, lf[u].push_back(tl);
}
void solve(){
    scanf("%lld", &n); ans = 0;
    if(n == 1){
        puts("0"); return;
    }
    memset(k, 0, sizeof k);
    for(int i = 1; i <= n; i++)
        e[i].clear(), e[i].shrink_to_fit(),
        lf[i].clear(), lf[i].shrink_to_fit(),
        p[i].clear(), p[i].shrink_to_fit(), p[i].push_back(0);
    for(int i = 1, u, v; i < n; i++) scanf("%lld%lld", &u, &v), e[u].push_back(v), e[v].push_back(u);
    d[1] = 0; init(1); dfs(1); printf("%lld\n", ans);
}
signed main(){
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int _; scanf("%*d%lld", &_); while(_--) solve();
    return 0;
}
