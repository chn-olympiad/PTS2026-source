// JXOI 2026 Day1 RP++!!
#include <bits/stdc++.h>

#define mem(a, b) memset(a, b, sizeof a)
// #define int long long
#define fi first
#define se second
#define LL long long
#define pb push_back
#define eb emplace_back
#define PII pair<int, int>
#define PDD pair<double, double>
#define IO ios::sync_with_stdio(false), cin.tie(0), cout.tie(0)
#define ull unsigned long long

using namespace std;

const double eps = 1e-8;
const int N = 505, M = 500005, INF = 0x3f3f3f3f;
const int Mod = 998244353;

int cas, T;
int n;
vector <PII> G[N];
int son[N][N], cnt[N];
int dp[N][N], g[N][N];
int pre[N][N], suf[N][N], siz[N];
int sum[N][N][N];
int res[N];
int ans;
int pw[5005];

inline void dfs(int u, int fa) {
    siz[u] = 1;
    for (int i = 0; i < (int)G[u].size(); i++) {
        int v = G[u][i].fi;
        if (v == fa) continue;
        son[u][++cnt[u]] = v;
        dfs(v, u);
        siz[u] += siz[v];
    }
    return ;
}

inline int qpow(int a, int b) {
    int res = 1;
    while (b) {
        if (b & 1) res = 1ll * res * a % Mod;
        a = 1ll * a * a % Mod;
        b >>= 1;
    }
    return res;
}

inline void DP(int u, int fa) {
    if (!cnt[u]) {
        dp[u][1] = 1;
        return ;
    }
    for (int i = 0; i < (int)G[u].size(); i++) {
        int v = G[u][i].fi;
        if (v == fa) continue;
        DP(v, u);
    }

    mem(pre, 0), mem(suf, 0);
    pre[0][0] = 1;
    for (int i = 1; i <= cnt[u]; i++) {
        int v = son[u][i];
        for (int sig = 1; sig <= siz[u]; sig++) {
            for (int j = 1; j <= min(siz[v], sig); j++) {
                if (!dp[v][j]) continue;
                pre[i][sig] = (pre[i][sig] + 1ll * dp[v][j] * pre[i - 1][sig - j] % Mod) % Mod;
            }
        }
    }
    suf[cnt[u] + 1][0] = 1;
    for (int i = cnt[u]; i >= 1; i--) {
        int v = son[u][i];
        for (int sig = 1; sig <= siz[u]; sig++) {
            for (int j = 1; j <= min(siz[v], sig); j++) {
                if (!dp[v][j]) continue;
                suf[i][sig] = (suf[i][sig] + 1ll * dp[v][j] * suf[i + 1][sig - j] % Mod) % Mod;
            }
        }
    }
    for (int i = 1; i <= cnt[u]; i++)
        for (int sig = 0; sig <= siz[u]; sig++) 
            for (int lsig = 0; lsig <= sig; lsig++) sum[u][i][sig] = (sum[u][i][sig] + 1ll * pre[i - 1][lsig] * suf[i + 1][sig - lsig] % Mod) % Mod;


    dp[u][0] = 0;
    for (int l = 1; l <= siz[u]; l++)
        for (int i = 1; i <= cnt[u]; i++) {
            int v = son[u][i];
            for (int sig = 0; sig <= siz[u] + 1 - l; sig++) {
                int pro = 1ll * sum[u][i][sig] * dp[v][l - 1] % Mod;
                dp[u][l] = (dp[u][l] + 1ll * pro * (l - 1) % Mod * pw[l - 1 + sig] % Mod) % Mod;
            }
        }
    
    return ;
}

inline void getans(int u, int fa) {
    if (!cnt[u]) return ;
    for (int i = 1; i <= cnt[u]; i++) {
        int v = son[u][i];
        int ID;
        for (int j = 0; j < (int)G[u].size(); j++) {
            int F = G[u][j].fi, id = G[u][j].se;
            if (F == v) {
                ID = id;
                break;
            }
        }

        for (int l = 1; l <= siz[v]; l++) {
            for (int sig = 0; sig <= siz[u] - l; sig++) {
                int pro = 1ll * sum[u][i][sig] * dp[v][l] % Mod;
                res[ID] = (res[ID] + 1ll * pro * pw[sig + l] % Mod * sig % Mod) % Mod;
            }
        }
    }

    for (int i = 0; i < (int)G[u].size(); i++) {
        int v = G[u][i].fi;
        if (v == fa) continue;
        else getans(v, u);
    }
    return ;
}

inline void calc(int u, int fa, int now) {
    ans = (ans + now) % Mod;
    for (int i = 0; i < (int)G[u].size(); i++) {
        int v = G[u][i].fi, id = G[u][i].se;
        if (v == fa) continue;
        calc(v, u, (now + res[id]) % Mod);
    }
    return ;
}

inline void Solve() {
    mem(dp, 0), mem(g, 0);
    mem(res, 0);
    mem(siz, 0), mem(son, 0);
    mem(sum, 0);
    dfs(1, 0);
    DP(1, 0);

    getans(1, 0);
    ans = 0;
    calc(1, 0, 0);

    cout << ans << '\n';
    return ;
}

inline void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) G[i].clear();
    for (int i = 1; i <= n; i++) cnt[i] = 0;
    for (int i = 1; i < n; i++) {
        int a, b;
        cin >> a >> b;
        G[a].pb({b, i}), G[b].pb({a, i});
    }
    
    if (n <= 500) Solve();
    else {
        cout << 0 << '\n';
        return ;
    }
}

signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    IO;
    pw[0] = 1;
    for (int i = 1; i <= 5000; i++) pw[i] = qpow(i, Mod - 2);
    cin >> cas >> T;
    while (T--) solve();
    return 0;
}
/*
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

// g++ recollector.cpp -o recollector.exe -std=gnu++14 -O2 -static
// Where All Miracles Begin
