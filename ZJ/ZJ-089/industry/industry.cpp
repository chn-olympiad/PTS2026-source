#include <bits/stdc++.h>
#define int long long
#define F(i, a, b) for (int i = (a); i <= (b); ++i)
#define D(i, a, b) for (int i = (a); i >= (b); --i)
#define pb push_back
#define sz(x) ((int)x.size())
#define pii pair<int,int>
#define fi first
#define se second
#define dout cerr
#define FIO ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
using namespace std;
#define pc putchar
void rd(int &x) {
    x = 0; char ch = getchar(); bool f = 0;
    while (ch > '9' || ch < '0') {
        if (ch == '-') f = 1;
        ch = getchar();
    }
    while (ch >= '0' && ch <= '9') {
        x = x * 10 + ch - '0', ch = getchar();
    }
    if (f) x = -x;
}
void wr(int x) {
    if (x < 0) pc('-'), x = -x;
    if (x > 9) wr(x / 10);
    pc(x % 10 + '0');
}
const int N = 1e5 + 5;
int ID;
int n, siz[N], wc[N], dep[N], fa[N], top[N];
vector<int> g[N];
void dfs1(int u, int p) {
    fa[u] = p, dep[u] = dep[p] + 1, siz[u] = 1;
    for (int v : g[u]) {
        if (v == p) continue;
        dfs1(v, u);
        siz[u] += siz[v];
        if (siz[v] > siz[wc[u]]) wc[u] = v;
    }
}
void dfs2(int u, int tp) {
    top[u] = tp;
    if (!wc[u]) return;
    dfs2(wc[u], tp);
    for (int v : g[u]) {
        if (v != fa[u] && v != wc[u]) dfs2(v, v);
    }
}
int lca(int u, int v) {
    while (top[u] != top[v]) (dep[top[u]] >= dep[top[v]] ? u = fa[top[u]] : v = fa[top[v]]);
    return (dep[u] < dep[v] ? u : v);
}
int dis(int u, int v) {
    return dep[u] + dep[v] - 2 * dep[lca(u, v)];
}
int rk[2005][2005], p[2005][2005];
string h[2005][2005];
int rt;
bool cmp(int u, int v) {
    return h[rt][u] > h[rt][v];
}
void dfs3(int u, int o) {
    h[rt][u] = "3";
    for (int v : g[u]) {
        if (v == o) continue;
        dfs3(v, u);
    }
    sort(g[u].begin(), g[u].end(), cmp);

    h[rt][u] = "2";

    for (int v : g[u]) {
        if (v == o) continue;
        h[rt][u] += h[rt][v];
    }

    h[rt][u].pb('1');
}
void sol() {
    rd(n);
    F(_, 1, n-1) {
        int u, v; rd(u), rd(v);
        g[u].pb(v), g[v].pb(u);
    }
    dfs1(1, 0);
    dfs2(1, 1);
    if (n <= 2000) {
        F(i, 1, n) rt = i, dfs3(i, 0);
        F(i, 1, n) {
            F(j, 1, n) p[i][j] = j;
            rt = i, sort(p[i] + 1, p[i] + 1 + n, cmp);
            int o = 0;
            F(j, 1, n) {
                while (o + 1 <= j && h[i][p[i][o + 1]] > h[i][p[i][j]]) ++o;
                rk[i][p[i][j]] = o + 1;
            }
        }
    }


    int q; rd(q);
    int o = 1;
    if (ID == 1) {
        F(i, 1, n) if (sz(g[i]) == n-1) o = i;
    }
    F(_, 1, q) {
        int s, t, ox, oy, r;
        rd(s), rd(t), rd(ox), rd(oy), rd(r);
        if (r == 1) {
            if (ox && oy) {
                wr(dis(s, t) + 1), pc('\n');
            } else if (!ox && !oy) {
                wr(s == t ? 1 : 0), pc('\n');
            } else {
                wr(1), pc('\n');
            }
            continue;
        }
        if (s == t) {
            wr(1), pc('\n');
            continue;
        }
        if (ID == 1) {
            int x = (ox ? dis(s, t) + 1 : 1);
            int y = (oy ? dis(s, t) + 1 : 1);
            int res = x * y;
            if (r >= 3) {
                wr(res), pc('\n');
            } else {
                if (s != o && t != o) {
                    if (ox == 0 && oy == 0) {
                        res -= (s != o && t != o && s != t);
                    } else if (ox ^ oy) {
                        res = 2;
                    } else {
                        res -= 2;
                    }
                }
                wr(res), pc('\n');
            }
            continue;
        }
        if (n <= 2000 && ox == 0 && oy == 0) {
            if (rk[s][t] <= r) pc('1'), pc('\n');
            else pc('0'), pc('\n');
            continue;
        }
        pc('0'), pc('\n');
    }
}
// 1 8 9 11 12
signed main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    rd(ID);
    sol();
    return 0;
}
