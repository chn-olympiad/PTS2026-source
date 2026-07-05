/*
Win@2026SX_Day1#AK!

有一束光 那瞬间 是什么痛得刺眼
你的视线 是谅解 为什么舍不得熄灭
我逆着光 却看见

那是泪光 那力量 我不想再去抵挡
面对希望 逆着光 感觉爱存在的地方
一直就在 我身旁

我以为我能后退
反复证明 这份爱 有多不对

还是要六连跪了么。

对不起大家，我也对不起我自己。
*/

#include <bits/stdc++.h>

#define pb push_back
#define ep emplace_back

using namespace std;

using ll = long long;

const int N = 510;
const int P = 998244353;

int n;
int mxdep[N], dep[N], siz[N];
vector <int> adj[N];
int f[N][N], ans, inv[N], cnt[N], upb[N];

int qpow (int base, int k) {
    int res = 1;
    while (k) {
        if (k & 1) res = res * 1ll * base % P;
        base = base * 1ll * base % P;
        k >>= 1;
    }
    return res;
}

void dfs (int u, int fa) {
    int g[N][N];
    siz[u] = 1; mxdep[u] = dep[u] = dep[fa] + 1; upb[u] = cnt[u] = 0; 
    for (auto& v : adj[u]) {
        if (v == fa) continue;
        memset (g[v], 0, sizeof g[v]);
        g[v][0] = 1;
    }
    for (auto& v : adj[u]) {
        if (v == fa) continue;
        dfs (v, u); mxdep[u] = max (mxdep[u], mxdep[v]);
        for (auto& w : adj[u]) {
            if (w == fa) continue;
            if (w == v)  continue;
            static int h[N];
            memset (h, 0, upb[u] + mxdep[v] - dep[v] + 2 << 2);
            for (int l = mxdep[v] - dep[v] + 1; l; l --)   
                if (f[v][l])
                for (int S = upb[u]; ~S; S --) h[S + l] = (h[S + l] + g[w][S] * 1ll * f[v][l]) % P;
            memcpy (g[w], h, upb[u] + mxdep[v] - dep[v] + 2 << 2);
        }
        upb[u] += mxdep[v] - dep[v] + 1;
        cnt[u] ++;
        siz[u] += siz[v];
    } upb[u] ++;
    for (auto& v : adj[u]) {
        if (v == fa) continue;
        int suv = 0;
        for (int S = upb[u]; ~S; S --) {
                // fprintf (stderr, "g[%d][%d] = %d\n", v, S);
            if (g[v][S])
            for (int j = mxdep[v] - dep[v] + 1; j; j --) {
                int prob = inv[j + S] * 1ll * g[v][S] % P * j % P * f[v][j] % P;
                // if (!prob) continue;
                f[u][j + 1] = (f[u][j + 1] + prob);
                if (f[u][j + 1] > P) f[u][1 + j] -= P;
                // fprintf (stderr, "Prob added from [s, v, l] = [%d, %d, %d] with %d\n", S, v, j, prob);
                suv = (suv + prob);
                if (suv > P) suv -= P;
            }
        }
        suv = (P + 1 - suv) % P;
        // fprintf (stderr, "ans added %d * %d = %d from edge %d -> %d\n", suv, siz[v], suv * 1ll * siz[v] % P, v, u);
        ans = (ans + suv * 1ll * siz[v] % P) % P;
    }
    if (u != 1 && adj[u].size () == 1) f[u][1] = 1;
    // for (int i = 1; i <= upb[u]; i ++) fprintf (stderr, "f[%d][%d] = %d\n", u, i, f[u][i]);
}

void work () {
    for (int i = 1; i <= n; i ++) adj[i].clear ();
    memset (f, 0, sizeof f); ans = 0;
    scanf ("%d", &n); 
    for (int i = 1, u, v; i < n; i ++) {
        scanf ("%d%d", &u, &v);
        adj[u].pb (v), adj[v].pb (u);
    }
    dfs (1, 0);
    printf ("%d\n", ans);
    // fprintf (stderr, "-------\n");
}

int main (void) {

    freopen ("recollector.in", "r", stdin);
    freopen ("recollector.out", "w", stdout);

    for (int i = 1; i <= 500; i ++) inv[i] = qpow (i, P - 2);

    int c, t; scanf ("%d%d", &c, &t);
    while (t --) work ();

    return 0;
}

/*
勇敢的告别
勇敢地向过去和未来告别
*/