#include <bits/stdc++.h>
#define ull unsigned long long
#define pii pair<int, int>
#define ll long long
#define pb push_back
#define fir first
#define sec second
using namespace std;

template<typename T> inline void write(T x, int f = -1) {
    if (x < 0) putchar('-'), x = -x;
    static short Stack[50], top(0);
    do Stack[++ top] = x % 10, x /= 10; while (x);
    while (top) putchar(Stack[top --] | 48);
    if (~ f) putchar(f ? '\n' : ' ');
}

const int N = 5e3 + 5, P = 998244353;
int n, d[N], siz[N];
ll inv[N], f[N][N], g[N][N], t[2][N][2], res[N][2];
vector<int> e[N];

void add(ll &x, ll y) { x = x + y < P ? x + y : x + y - P; }

ll qpow(ll base, int power = P - 2) {
    ll res = 1; while (power) {
        if (power & 1) res = res * base % P;
        base = base * base % P; power >>= 1;
    } return res;
}

void dfs(int u, int fa) {
    if (e[u].size() + (! fa) <= 1) {
        d[u] = 1, siz[u] = 1;
        f[u][1] = 1, g[u][1] = 0;
        return ;
    }

    siz[u] = 1;
    for (int i : e[u]) if (i != fa) {
        dfs(i, u), siz[u] += siz[i];
        d[u] = max(d[u], d[i] + 1);
    }

    int M = 0, son = 0;
    for (int x = 0; x < 2; x ++)
        for (int k = 0; k <= n; k ++)
            for (int p = 0; p < 2; p ++)
                t[x][k][p] = ! (x | k | p);
    
    for (int i : e[u]) if (i != fa) {
        ++ son, M += d[i];

        int x = son & 1, y = x ^ 1;
        for (int k = 0; k <= M; k ++)
            for (int p = 0; p < 2; p ++)
                t[x][k][p] = 0;

        for (int k = 0; k <= M - d[i]; k ++) {
            if ((! t[y][k][0]) && (! t[y][k][1])) continue;
            for (int j = 1; j <= d[i]; j ++) {
                add(t[x][j + k][0], t[y][k][0] * f[i][j] % P);
                add(t[x][j + k][1], t[y][k][1] * f[i][j] % P);
                add(t[x][j + k][1], t[y][k][0] * g[i][j] % P);
            }
        }
    }

    int x = son & 1, y = x ^ 1;

    for (int i : e[u]) if (i != fa) {
        for (int k = 0; k <= M; k ++)
            for (int p = 0; p < 2; p ++)
                t[y][k][p] = t[x][k][p];

        ll num = qpow(f[i][d[i]]);
        for (int k = M - d[i]; ~ k; k --) {
            res[k][0] = t[y][d[i] + k][0] * num % P;
            add(t[y][d[i] + k][1], P - res[k][0] * g[i][d[i]] % P);
            res[k][1] = t[y][d[i] + k][1] * num % P;
            if ((! res[k][0]) && (! res[k][1])) continue;
            for (int j = 1; j < d[i]; j ++) {
                add(t[y][j + k][0], P - res[k][0] * f[i][j] % P);
                add(t[y][j + k][1], P - res[k][1] * f[i][j] % P);
                add(t[y][j + k][1], P - res[k][0] * g[i][j] % P);
            }
        }

        for (int k = 0; k <= M - d[i]; k ++) {
            if ((! res[k][0]) && (! res[k][1])) continue;
            for (int j = 1; j <= d[i]; j ++) {
                ll poss = inv[j + k] * j % P;
                ll val = f[i][j] * poss % P;
                add(f[u][j + 1], res[k][0] * val % P);
                add(g[u][j + 1], res[k][0] * val % P * (siz[u] - siz[i] - 1) % P);
                add(g[u][j + 1], res[k][1] * val % P);
                add(g[u][j + 1], res[k][0] * g[i][j] % P * poss % P);
            }
        }
    }
}

void solve() {
    scanf("%d", &n);
    for (int i = 1; i < n; i ++) {
        int u, v; scanf("%d %d", &u, &v);
        e[u].pb(v), e[v].pb(u);
    }

    for (int i = 1; i <= n; i ++)
        inv[i] = qpow(i);

    dfs(1, 0);

    ll tot = 0;
    for (int i = 1; i <= d[1]; i ++)
        add(tot, g[1][i]);

    write(tot, 1);

    for (int i = 1; i <= n; i ++) {
        fill(f[i] + 1, f[i] + 1 + d[i], 0);
        fill(g[i] + 1, g[i] + 1 + d[i], 0);
        e[i].clear(); d[i] = siz[i] = 0;
    }
}

signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);

    int c, t; scanf("%d %d", &c, &t);
    while (t --) solve();

    return 0;
}