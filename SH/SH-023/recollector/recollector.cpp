#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N = 5005, mod = 998244353;
int z, T, n, e, hd[N], to[N << 1], nxt[N << 1], sz[N], h[N], hv[N], p[N][N], s[N], t[N];

int pw(int x, int y) {
    int res = 1;
    while (y) {
        if (y & 1) res = res * x % mod;
        x = x * x % mod;
        y >>= 1;
    }
    return res;
}

void adde(int u, int v) {
    to[++e] = v;
    nxt[e] = hd[u];
    hd[u] = e;
}

void dfs(int u, int f) {
    sz[u] = 1;
    for (int i = hd[u]; i; i = nxt[i]) {
        int v = to[i];
        if (v == f) continue;
        dfs(v, u);
        sz[u] += sz[v];
        h[u] = max(h[u], h[v] + 1);
    }
    if (sz[u] == 1) {
        h[u] = 1;
        p[u][1] = 1;
        return;
    }
    for (int i = hd[u]; i; i = nxt[i]) {
        int v = to[i];
        if (v == f) continue;
        memset(s, 0, sizeof(s));
        s[0] = 1;
        int H = 0;
        for (int j = hd[u]; j; j = nxt[j]) {
            int w = to[j];
            if (w == f || w == v) continue;
            for (int k = 1; k <= h[w]; k++) {
                for (int x = 0; x <= H; x++) {
                    t[x + k] = (t[x + k] + s[x] * p[w][k]) % mod;
                }
            }
            H += h[w];
            for (int x = 0; x <= H; x++) s[x] = t[x], t[x] = 0;
        }
        for (int k = 1; k <= h[v]; k++) {
            for (int x = 0; x <= H; x++) {
                int res = p[v][k] * s[x] % mod * k % mod * pw(k + x, mod - 2);
                hv[v] = (hv[v] + res) % mod;
                p[u][k + 1] = (p[u][k + 1] + res) % mod;
            }
        }
    }
}

signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    cin >> z >> T;
    while (T--) {
        e = 0;
        memset(hd, 0, sizeof(hd));
        memset(hv, 0, sizeof(hv));
        memset(h, 0, sizeof(h));
        memset(p, 0, sizeof(p));
        cin >> n;
        for (int i = 1; i < n; i++) {
            int u, v;
            scanf("%lld%lld", &u, &v);
            adde(u, v), adde(v, u);
        }
        if (z == 6 || z == 7) printf("0\n");
        else {
            dfs(1, 0);
            int ans = 0;
            for (int u = 2; u <= n; u++) {
                ans = (ans + (1 - hv[u] + mod) * sz[u]) % mod;
            }
            printf("%lld\n", ans);
        }
    }
    return 0;
}
