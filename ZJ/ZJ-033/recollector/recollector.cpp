#include <bits/stdc++.h>
using namespace std;

typedef long long LL;

const int N = 5050;
const LL mod = 998244353;

int c, T, n, sz[N], siz[N];
LL f[N][N], f1[N], f2[N], inv[N], res[N];
vector<int> g[N];


LL power(LL x, LL y) {
    LL z = 1;
    while (y) {
        if (y & 1) z = z * x % mod;
        x = x * x % mod; y >>= 1;
    }
    return z;
}

void dfs(int u, int fa) {
    sz[u] = 1; int son = 0;
    siz[u] = 1;
    for (auto v : g[u]) {
        if (v == fa) continue;
        dfs(v, u); sz[u] = max(sz[u], sz[v] + 1);
        if (sz[v] > sz[son]) son = v;
        siz[u] += siz[v];
    }
    // cout << "u = " << u << " " << (int) g[u].size() << " fa = " << fa << endl;
    memset(f[u], 0, sizeof(f[u]));
    if (son == 0) {
        f[u][1] = 1; return;
    }
    // if (u == 4) cout << "son = " << son << endl;
    // cout << "u = " << u << " son = " << son << endl;
    int sm = 0;
    memset(f1, 0, sizeof(f1));
    
    f1[0] = 1;
    for (auto v : g[u]) {
        if (v == son || v == fa) continue;
        memset(f2, 0, sizeof(f2));
        for (int i = sm; i >= 0; i--) {
            for (int j = sz[v]; j >= 1; j--) {
                f2[i + j] = (f2[i + j] + f1[i] * f[v][j]) % mod;
            }
        }
        for (int i = 0; i <= sm + sz[v]; i++)
            f1[i] = f2[i];
        sm += sz[v];
    }
    memset(f2, 0, sizeof(f2));
    for (int i = sm; i >= 0; i--) {
        for (int j = sz[son]; j >= 1; j--) {
            LL p = f1[i] * f[son][j] % mod * j % mod * inv[i + j] % mod;
            // if (son == 19)
            // cout << "son = " << son << " i = " << i << " j = " << j << " f1 = " << f1[i] << " f = " << f[son][j] << " p = " << p << endl;
            res[son] = (res[son] + p) % mod;
            f[u][j + 1] = (f[u][j + 1] + p) % mod;
            f2[i + j] = (f2[i + j] + f1[i] * f[son][j]) % mod;
        }
    }
    for (int i = 0; i <= sm + sz[son]; i++)
        f1[i] = f2[i];
    sm += sz[son];
    for (auto v : g[u]) {
        if (v == son || v == fa) continue;
        // if (v == 477) {
        //     cout << "v = " << v << endl;
        // }
        for (int i = 1; i <= sm; i++)
            f2[i] = f1[i];
        LL x = 0, nm = 0;
        for (int i = 1; i <= sz[v]; i++) {
            if (f[v][i]) {
                nm = i; x = power(f[v][i], mod - 2);
                break;
            }
        }
        // if (v == 3) {
        //     cout << "x = " << x << " nm = " << nm << endl;
        // }
        // if (v == 477) cout << "x = " << x << endl;
        for (int i = nm + 1; i <= sm; i++) {
            for (int j = nm + 1; j <= sz[v]; j++) {
                if (j >= i) continue;
                LL p = f2[i - j] * f[v][j] % mod * j % mod * inv[i] % mod;
                // if (v == 3) {
                //     cout << "i = " << i << " j = " << j << " f2 = " << f2[i - j] << " f = " << f[v][j] << " p = " << p << endl;
                // }
                res[v] = (res[v] + p) % mod;
                f[u][j + 1] = (f[u][j + 1] + p) % mod;
                f2[i] = (f2[i] - f[v][j] * f2[i - j] % mod + mod) % mod;
            }
            f2[i - nm] = (f2[i - nm] + f2[i] * x) % mod;
            f2[i] = 0;
            LL p = f2[i - nm] * f[v][nm] % mod * nm % mod * inv[i] % mod;
            // if (v == 3) {
            //     cout << "i = " << i << " nm = " << nm << " f2 = " << f2[i - nm] << " f = " << f[v][nm] << " p = " << p << endl;
            // }
            res[v] = (res[v] + p) % mod;
            f[u][nm + 1] = (f[u][nm + 1] + p) % mod;
            // if (v == 76) cout << "i = " << i << " p = " << p << " " << nm << endl;
            // if (v == 477) cout << "p = " << p << " nm = " << nm << " x = " << x << endl;
        }
    }
    // if (u == 19 || u == 6)
    // for (int i = 1; i <= sz[u]; i++) {
    //     cout << "u = " << u << " i = " << i << " f = " << f[u][i] << endl;
    // }
    LL sum = 0;
    for (int i = 1; i <= sz[u]; i++) {
        sum = (sum + f[u][i]) % mod;
    }
    // if (sum != 1) {
    //     cout << "qwq sum = " << sum << endl;
    //     cout << "u = " << u << " " << g[u].size() << " " << sz[u] << endl;
    //     for (int i = 1; i <= sz[u]; i++) {
    //         cout << "i = " << i << " f = " << f[u][i] << endl;
    //     }
    //     cout << "son = " << son << endl;
    //     for (auto v : g[u]) {
    //         if (v == fa) continue;
    //         for (int i = 1; i <= sz[v]; i++) {
    //             cout << "v = " << v << " i = " << i << " f = " << f[v][i] << endl;
    //         }
    //     }
    //     exit(0);
    // }
    // cout << "u = " << u << " fa = " << fa << endl;
}

int main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    scanf("%d%d", &c, &T);
    int cnt = 0;
    while (T--) {
        for (int i = 1; i <= n; i++)   
            g[i].clear();
        memset(res, 0, sizeof(res));

        scanf("%d", &n);
        for (int i = 1; i <= n - 1; i++) {
            int u, v; scanf("%d%d", &u, &v);
            g[u].push_back(v);
            g[v].push_back(u);
        }
        cnt++;
        // if (cnt != 5) continue;
        // cout << endl;
        for (int i = 1; i <= n; i++)
            inv[i] = power(i, mod - 2);
        dfs(1, 0);
        LL ans = 0, sum = 0;
        for (int i = 2; i <= n; i++) {
            ans = (ans + res[i] * siz[i]) % mod;
            sum = (sum + siz[i]) % mod;
            // cout << "i = " << i << " res = " << res[i] % mod << endl;
        }
        printf("%lld\n", (sum - ans + mod) % mod);
    }
    return 0;
}
/*
0 1
19
4 6
10 16
1 13
3 11
16 17
10 2
4 11
7 8
19 18
10 15
14 1
12 5
9 17
9 4
12 11
10 7
12 14
19 4
*/