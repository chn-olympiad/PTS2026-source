#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define MAXN 5005
#define MAXK 16
const int MOD(998244353);

bool St;

int cid, t, n; ll ans; int dmx[MAXN], siz[MAXN], inv[MAXN], tp[MAXN]; vector<int> e[MAXN], g[MAXN]; int f[MAXN][MAXN], dp[MAXK][MAXN];

ll qpow(ll x, int k=MOD-2){ll res(1); for (; k; k>>=1, (x*=x)%=MOD) if (k & 1) (res*=x)%=MOD; return res;}

void dfs1(int x, int fa){dmx[x] = siz[x] = 1; for (auto v: e[x]) if (v ^ fa) g[x].push_back(v), dfs1(v, x), dmx[x] = max(dmx[x], dmx[v]+1), siz[x] += siz[v];}

void sol(int x, int d, int l, int r, int k){
    if (l == r){
        int v(g[x][l]);
        for (int i(1); i<=dmx[v]; ++i) for (int j(0); j<=k; ++j){
            int P(1ll*dp[d-1][j]*f[v][i]%MOD*i%MOD*inv[i+j]%MOD);
            // if (x == 1) cerr << l << ' ' << i << ' ' << j << ' ' << P << ' ' << dp[d-1][j] << ' ' << f[v][i] << '\n';
            (ans += 1ll*P*(siz[x]-1-siz[v])) %= MOD; (f[x][i+1] += P) %= MOD;
        }
        return;
    }
    int mid((l+r)>>1); for (int i(0); i<=k; ++i) dp[d][i] = dp[d-1][i]; int kp(k);
    // if (!l && r == 1) cerr << dp[d][1] << ' ' << k << '\n';
    for (int a(l); a<=mid; ++a){
        int v(g[x][a]); for (int j(0); j<=k; ++j) tp[j] = dp[d][j], dp[d][j] = 0;
        for (int i(1); i<=dmx[v]; ++i) for (int j(0); j<=k; ++j) dp[d][i+j] = (dp[d][i+j]+1ll*tp[j]*f[v][i]) % MOD; k += dmx[v];
    }
    sol(x, d+1, mid+1, r, k); for (int i(0); i<=kp; ++i) dp[d][i] = dp[d-1][i]; for (int i(kp+1); i<=k; ++i) dp[d][i] = 0; k = kp;
    // cerr << kp << ' ' << dp[d-1][0] << ' ' << dp[d][0] << '\n';
    for (int a(mid+1); a<=r; ++a){
        int v(g[x][a]); for (int j(0); j<=k; ++j) tp[j] = dp[d][j], dp[d][j] = 0;
        // if (a == 2) cerr << v << ' ' << f[v][1] << ' ' << tp[0] << '\n';
        for (int i(1); i<=dmx[v]; ++i) for (int j(0); j<=k; ++j) dp[d][i+j] = (dp[d][i+j]+1ll*tp[j]*f[v][i]) % MOD; k += dmx[v];
    }
    // if (r == 2) cerr << dp[d][1] << '\n';
    sol(x, d+1, l, mid, k); for (int i(0); i<=k; ++i) dp[d][i] = 0;
}
void dfs(int x, int fa){
    if (g[x].empty()){f[x][1] = 1; return;} for (auto v: g[x]) dfs(v, x); dp[0][0] = 1; sol(x, 1, 0, g[x].size()-1, 0);
}

bool Ed;

signed main(){
    freopen("recollector.in", "r", stdin); freopen("recollector.out", "w", stdout);
    // cerr << (&St-&Ed)/1024.0/1024.0 << '\n';
    ios::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    for (int i(1); i<MAXN; ++i) inv[i] = qpow(i);

    for (cin >> cid >> t; t; --t){
        cin >> n; for (int i(1), u, v; i<n; ++i) cin >> u >> v, e[u].push_back(v), e[v].push_back(u); dfs1(1, 0); dfs(1, 0);
        cout << ans << '\n';
        // cerr << f[2][2] << ' ' << f[2][1] << '\n';
        for (int i(1); i<=n; ++i){
            e[i].clear(), e[i].shrink_to_fit(), g[i].clear(), g[i].shrink_to_fit(); for (int j(0); j<=dmx[i]; ++j) f[i][j] = 0;
        }
        memset(dp, 0, sizeof(dp)); ans = 0;
        // cerr << accumulate(dmx+1, dmx+n+1, 0ll) << '\n';
    }

    return 0;
}

/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

665496238
549034400

0 1
1
1

0

0 1
3
1 2
1 3

1

0 1
4
1 2
1 3
1 4

0 1
4
1 2
1 3
2 4

0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/