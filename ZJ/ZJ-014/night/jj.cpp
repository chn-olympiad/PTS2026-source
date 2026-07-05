#include <bits/stdc++.h>
#define pvv pair<vector<int>, vector<int> >
#define ull unsigned long long
using namespace std;
const int N = 255, M = 2000200, mod = 10000019;
const ull base = 13770000007;
ull pw[N];
int n;
int f[N][N];
struct State{
    int p, q, x, y;
    State() {}
    State(int a, int b, int c, int d)
        : p(a), q(b), x(c), y(d) {}
    bool operator<(const State &_) const{
        if (p != _.p) return p < _.p;
        if (q != _.q) return q < _.q;
        if (x != _.x) return x < _.x;
        return y < _.y;
    }
    bool operator==(const State &_) const{
        return p == _.p && q == _.q && x == _.x && y == _.y;
    }
};
vector<int> sx, sy, tx, ty;
ull hx, hhx;
bool ok;
int x[N], y[N], sm;
struct Hash{
    int h[mod], nxt[M], del[M], ct, tot;
    ull vl[M];
    bool add(ull p) {
        int u = p % mod;
        for (int i = h[u]; i; i = nxt[i]) if (vl[i] == p) return 1;
        if (!h[u]) del[++ct] = u;
        ++tot, nxt[tot] = h[u], vl[tot] = p, h[u] = tot;
        return 0;
    }
    void clr() {
        for (int i = 1; i <= ct; ++i) h[del[i]] = 0;
        tot = ct = 0;
        return;
    }
} mp;
void dfs(int n, int m, ull hx, ull hy) {
    if ((!n && (m & 1)) || mp.add(hx * base + hy) || ok) return;
    ++sm;
    if (hx == hhx && !hy) {
        ok = 1;
        return;
    }
    if (n >= 2) {
        int u = x[n - 1], v = x[n - 2];
        y[m] = u ^ v, dfs(n - 2, m + 1, hx - pw[n - 1] * u - pw[n - 2] * v, hy + pw[m] * (u ^ v));
        x[n - 1] = u, x[n - 2] = v;
    }
    if (m >= 2) {
        int u = y[m - 1], v = y[m - 2];
        x[n] = u ^ v, dfs(n + 1, m - 2, hx + pw[n] * (u ^ v), hy - pw[m - 1] * u - pw[m - 2] * v);
        y[m - 1] = u, y[m - 2] = v;
    }
    return;
}
int ic, T;
signed main() {
    freopen("night4.in", "r", stdin);
    pw[0] = 1;
    for (int i = 1; i < N; ++i) pw[i] = pw[i - 1] * base;
    scanf("%d%d", &ic, &T);
    while (T--) {
        int n, m; sx.clear(), tx.clear(), hx = hhx = 0;
        scanf("%d%d", &n, &m);
        for (int i = 1, x; i <= n; ++i) {
            scanf("%d", &x);
            if (x != 1 && i <= n - 10) hx += pw[sx.size()] * x, sx.emplace_back(x);
        }
        for (int i = 1, x; i <= m; ++i) {
            scanf("%d", &x);
            if (x != 1) hhx += pw[tx.size()] * x, tx.emplace_back(x);
        }
        for (int i = 0; i < sx.size(); ++i) x[i] = sx[i];
        vector<int> cp;
        mp.clr(), ok = 0, dfs(sx.size(), 0, hx, 0);
        puts(ok ? "Yes" : "No");
        cerr << sm << '\n';
    }
    return 0;
}