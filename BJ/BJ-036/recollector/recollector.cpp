#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int MAXN = 5005, MOD = 998244353;
void add(int &x, int y){
    (x += y) >= MOD ? x -= MOD : 0;
}
void dec(int &x, int y){
    (x -= y) < 0 ? x += MOD : 0;
}
ll qpow(ll x, ll y){
    ll res = 1;
    for (; y; y >>= 1, x = x * x % MOD){
        if (y & 1){
            res = res * x % MOD;
        }
    }
    return res;
}
ll getInv(ll x){
    return qpow(x, MOD - 2);
}
vector<int> G[MAXN];
int f[MAXN][MAXN], p[MAXN], siz[MAXN], len[MAXN], son[MAXN], inv[MAXN];
void dfs1(int u, int fa){
    len[u] = 1;
    siz[u] = 1;
    son[u] = 0;
    for (auto v: G[u]){
        if (v == fa){
            continue;
        }
        dfs1(v, u);
        siz[u] += siz[v];
        len[u] = max(len[u], len[v] + 1);
        if (len[v] > len[son[u]]){
            son[u] = v;
        }
    }
}
int g[MAXN], tg[MAXN], h[MAXN];
void dfs2(int u, int fa){
    int cnt = 0;
    for (auto v: G[u]){
        if (v == fa){
            continue;
        }
        dfs2(v, u);
        cnt++;
    }
    if (!cnt){
        f[u][1] = 1;
        return;
    }
    memset(g, 0, sizeof(g));
    int sum = 0;
    g[0] = 1;
    for (auto v: G[u]){
        if (v == fa || v == son[u]){
            continue;
        }   
        memcpy(tg, g, sizeof(g));
        memset(g, 0, sizeof(g));
        for (int x = 0; x <= sum; x++){
            for (int y = 1; y <= len[v]; y++){
                add(g[x + y], (ll)tg[x] * f[v][y] % MOD);
            }
        }
        sum += len[v];
    }
    if (son[u]){
        for (int x = 1; x <= len[son[u]]; x++){
            for (int y = 0; y <= sum; y++){
                int num = (ll)f[son[u]][x] * g[y] % MOD * x % MOD * inv[x + y] % MOD;
                add(f[u][x + 1], num);
                add(p[son[u]], num);
            }
        }
        memcpy(tg, g, sizeof(g));
        memset(g, 0, sizeof(g));
        for (int x = 0; x <= sum; x++){
            for (int y = 1; y <= len[son[u]]; y++){
                add(g[x + y], (ll)tg[x] * f[son[u]][y] % MOD);
            }
        }
        sum += len[son[u]];
    }
    for (auto v: G[u]){
        if (v == fa || v == son[u]){
            continue;
        }
        for (int x = sum; x >= 0; x--){
            if (x > sum - len[v]){
                h[x] = 0;
                continue;
            }
            h[x] = g[x + len[v]];
            for (int y = 1; y < len[v]; y++){
                dec(h[x], (ll)f[v][y] * h[x + len[v] - y] % MOD);
            }
            h[x] = (ll)h[x] * getInv(f[v][len[v]]) % MOD;
        }
        for (int x = 1; x <= len[v]; x++){
            for (int y = 0; y <= sum - len[v]; y++){
                int num = (ll)f[v][x] * h[y] % MOD * x % MOD * inv[x + y] % MOD;
                add(f[u][x + 1], num);
                add(p[v], num);
            }
        }
    }
}
int main(){
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int C, T;
    cin >> C >> T;
    for (int i = 1; i < MAXN; i++){
        inv[i] = getInv(i);
    }
    while (T--){
        memset(f, 0, sizeof(f));
        memset(p, 0, sizeof(p));
        int n;
        cin >> n;
        for (int i = 1; i <= n; i++){
            G[i].clear();
        }
        for (int i = 1; i < n; i++){
            int u, v;
            cin >> u >> v;
            G[u].push_back(v);
            G[v].push_back(u);
        }
        dfs1(1, 0);
        dfs2(1, 0);
        int ans = 0;
        for (int i = 2; i <= n; i++){
            add(ans, (ll)(MOD + 1 - p[i]) * siz[i] % MOD);
        }
        cout << (ans % MOD + MOD) % MOD << '\n';
    }
    return 0;
}