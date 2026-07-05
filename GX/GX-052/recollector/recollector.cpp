#include <bits/stdc++.h>
using namespace std;

#define rep(i, s, t) for(int i = s, rep##i = t; i <= rep##i; ++i)
#define per(i, t, s) for(int i = t, per##i = s; i >= per##i; --i)
#define gc getchar
#define pb push_back
typedef long long ll;

int rd() {
    int x = 0, f = 1;
    char ch = gc();
    while(!isdigit(ch)) {if(ch == '-') f = 0; ch = gc();}
    while( isdigit(ch)) {x = (x << 3) + (x << 1) + (ch ^ 48), ch = gc();}
    return f ? x : -x;
}

constexpr int N = 5005;
constexpr int mod = 998244353;

bool m1;

ll add(const ll &a, const ll &b) {return a + b >= mod ? a + b - mod : a + b;}
ll fpow(ll a, ll b) {
    ll res = 1;
    while(b) {
        if(b & 1) res = 1ll * res * a % mod;
        a = 1ll * a * a % mod; b >>= 1;
    }
    return res;
}
ll fac[N], inv[N], INV[N];

int n, fa[N], sz[N], len[N];
vector<int> G[N];
ll f[N][N], g[N], g0[N], F[N];

void dfs0(int u, int f) {
    sz[u] = 1; fa[u] = f;
    for(auto v : G[u]) if(v ^ f) {
        dfs0(v, u);
        sz[u] += sz[v];
        len[u] = max(len[u], len[v] + 1);
    }
}

void dfs(int u) {
    int lim = 0;
    for(auto v : G[u]) if(v ^ fa[u]) lim += len[v] + 1;
    
    if(G[u].size() == 1 && G[u][0] == fa[u]) f[u][1] = 1;

    for(auto v : G[u]) if(v ^ fa[u]) 
        dfs(v);

    for(auto v : G[u]) if(v ^ fa[u]) {
        rep(i, 0, lim) g[i] = g0[i] = 0;
        g[0] = 1;
        for(auto p : G[u]) if((p ^ fa[u]) && (p ^ v)) {
            rep(j, 1, len[p] + 1) {
                if(!f[p][j]) continue;
                per(k, lim, j) {
                    if(!g[k - j] || !f[p][j]) continue;
                    //printf("%d %d %d %d %d | %lld %lld\n", u, v, p, j, k - j, f[p][j], g[u][k - j]);
                    g0[k] = add(g0[k], 1ll * g[k - j] * f[p][j] % mod) % mod;
                }
            }
            rep(k, 0, lim) g[k] = g0[k], g0[k] = 0;//, printf(" %lld ", g[u][k]);
            //puts("");
        }
        rep( k, 0, lim)  {
            if(!g[k]) continue;
            rep(j, 1, len[v] + 1) {
                if(!f[v][j] || !g[k]) continue;
                //printf("%d %d %d %d | %lld %lld\n", u, v, j, k, f[v][j], g[u][k]);
                f[u][j + 1] = (add(f[u][j + 1], 1ll * f[v][j] * g[k] % mod * j % mod * INV[j + k] % mod));
                F[v] = add(F[v], 1ll * f[v][j] * g[k] % mod * j % mod * INV[j + k] % mod);
            }
        }
    }
}

/*
void dfs2(int u) {
    for(auto v : G[u]) if(v ^ fa[u]) {
        dfs2(v);
        F[u] = add(F[u], F[v]);
    }
}
*/

void solve() {
    n = rd();
    rep(i, 2, n) {
        int u = rd(), v = rd();
        G[u].pb(v); G[v].pb(u);
    }
    dfs0(1, 0);
    dfs(1);

    // rep(i, 1, n) {
    //     printf("%d: ", i);
    //     rep(j, 1, len[i] + 1) printf("%lld ", f[i][j]);
    //     puts("");
    // }

    // rep(i, 1, n) printf("%lld ", F[i]);
    // puts("");

    ll ans = 0;
    rep(i, 2, n) ans = add(ans, 1ll * (mod + 1 - F[i]) * sz[i] % mod);
    printf("%lld\n", ans);

    rep(i, 1, n) rep(j, 0, n) f[i][j] = g[j] = 0;
    rep(i, 1, n) F[i] = 0, G[i].clear(), G[i].shrink_to_fit(), len[i] = sz[i] = 0;
}

bool m2;

int main() {
    // cerr << (&m2 - &m1) / 1024.0 / 1024.0 << "MB\n";
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);

    fac[0] = 1;
    rep(i, 1, N - 5) fac[i] = 1ll * fac[i - 1] * i % mod;
    inv[N - 5] = fpow(fac[N - 5], mod - 2);
    per(i, N - 6, 0) inv[i] = 1ll * inv[i + 1] * (i + 1) % mod;
    rep(i, 1, N - 5) INV[i] = 1ll * inv[i] * fac[i - 1] % mod;


    //printf("1/3, 2/3: %lld %lld\n", 1 * fpow(3, mod - 2) % mod, 2 * fpow(3, mod - 2) % mod);
    //printf("1/3, 2/3: %lld %lld\n", 1 * inv[3] % mod, 2 * inv[3] % mod);

    int cs = rd(), t = rd();
    while(t--) solve();
    return 0;
}