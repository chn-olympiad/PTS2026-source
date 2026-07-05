#include <bits/stdc++.h>
// char *p1, *p2, buf[100000];
// #define getchar() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, 100000, stdin), p1 == p2) ? EOF : *p1++)
using namespace std;

template <typename T> void read(T &x) {
    x = 0; int f = 1; char ch = getchar();
    while (!isdigit(ch)) f = (ch == '-') ? -1 : f, ch = getchar();
    while (isdigit(ch)) x = x * 10 + (ch & 15), ch = getchar();
    x *= f;
}
template <typename T> void write(T x) {
    if (x < 0) putchar('-'), x = -x;
    static short Stack[40], top(0);
    do Stack[++top] = x % 10; while (x /= 10);
    while (top) putchar(Stack[top--] | 48);
    putchar('\n');
}

const int N = 100005, M = N << 1;
int c, n, m, hd[N], to[M], nxt[M], ce;

void adde(int u, int v) {
    to[++ce] = v, nxt[ce] = hd[u], hd[u] = ce;
}

namespace Sub1 {
    int d[N], rt;
    vector <int> path(int s, int t) {
        vector <int> v;
        if (s == t) v.push_back(s);
        else if (s == rt || t == rt) v.push_back(s), v.push_back(t);
        else v.push_back(s), v.push_back(t), v.push_back(rt);
        return v;
    }
    bool check(int s, int t, int r) {
        if (s == t) return 1;
        if (r == 1) return 0;
        if (s == rt) return 1;
        return r >= 3 || t == rt;
    }
    void solve() {
        read(n);
        for (int i = 1, u, v; i < n; i++) {
            read(u), read(v);
            d[u]++, d[v]++;
            adde(u, v), adde(v, u);
        }
        for (int i = 1; i <= n; i++)
            if (d[i] == n - 1) rt = i;
        // printf("rt = %d\n", rt);
        read(m);
        while (m--) {
            vector <int> X, Y;
            int s, t, ox, oy, r;
            read(s), read(t), read(ox), read(oy), read(r);
            if (ox == 0) X.push_back(s);
            else X = path(s, t);
            if (oy == 0) Y.push_back(t);
            else Y = path(s, t);

            int ans = 0;
            for (auto x : X) for (auto y : Y) {
                ans += check(x, y, r);
            }
            write(ans);
        }
    }
}

namespace Sub2 {
    int fa[N][17], dep[N];
    void dfs(int u, int f) {
        dep[u] = dep[fa[u][0] = f] + 1;
        for (int i = 1; i < 17; i++)
            fa[u][i] = fa[fa[u][i - 1]][i - 1];
        for (int i = hd[u]; i; i = nxt[i])
            if (to[i] ^ f) dfs(to[i], u);
    }
    int lca(int u, int v) {
        if (dep[u] < dep[v]) swap(u, v);
        for (int i = 16; ~i; i--) if (dep[fa[u][i]] >= dep[v]) u = fa[u][i];
        for (int i = 16; ~i; i--) if (fa[u][i] ^ fa[v][i]) u = fa[u][i], v = fa[v][i];
        return u == v ? u : fa[u][0];
    }
    void solve() {
        read(n);
        for (int i = 1, u, v; i < n; i++) {
            read(u), read(v), adde(u, v), adde(v, u);
        }
        dfs(1, 0);
        read(m);
        while (m--) {
            int s, t, ox, oy, r;
            read(s), read(t), read(ox), read(oy), read(r);
            if (s == t) write(1);
            else if (ox == 0 && oy == 0) write(0);
            else if (ox == 0 || oy == 0) write(1);
            else write(dep[s] + dep[t] - 2 * dep[lca(s, t)] + 1);
        }
    }
}

namespace Sub3 {
    const int B = 2005;
    vector <int> vec[B], son[B];
    int rt, dep[B], mxd[B], f[B][B];
    void dfs(int u, int f) {
        mxd[u] = dep[u] = dep[f] + 1;
        for (int i = hd[u]; i; i = nxt[i]) {
            if (to[i] == f) continue;
            dfs(to[i], u);
            son[u].push_back(to[i]);
            mxd[u] = max(mxd[u], mxd[to[i]]);
        }
    }

    bool comp(int a, int b) {
        for (int i = 0; i < (int)min(son[a].size(), son[b].size()); i++) {
            if (f[rt][son[a][i]] == f[rt][son[b][i]]) continue;
            return f[rt][son[a][i]] < f[rt][son[b][i]];
        }
        return son[a].size() > son[b].size();
    }
    bool equal(int a, int b) {
        if (son[a].size() != son[b].size()) return 0;
        for (int i = 0; i < (int)son[a].size(); i++) {
            if (f[rt][son[a][i]] != f[rt][son[b][i]]) return 0;
        }
        return 1;
    }

    void solve() {
        read(n);
        for (int i = 1, u, v; i < n; i++) {
            read(u), read(v), adde(u, v), adde(v, u);
        }

        for (rt = 1; rt <= n; rt++) {
            for (int i = 0; i < n; i++) vec[i].clear();
            for (int i = 1; i <= n; i++) son[i].clear();
            dfs(rt, 0);
            for (int i = 1; i <= n; i++) vec[mxd[i] - dep[i]].push_back(i);
            for (int i = 0, pos = n; i < n; i++) {
                if (i == 0) {
                    for (auto x : vec[0]) f[rt][x] = n - vec[0].size() + 1;
                } else {
                    for (auto u : vec[i]) {
                        sort(son[u].begin(), son[u].end(), [&](int x, int y) {
                            return f[rt][x] < f[rt][y];
                        });
                    }
                    sort(vec[i].begin(), vec[i].end(), comp);

                    int now = pos;
                    for (int x = (int)vec[i].size() - 1; x >= 0; x--) {
                        int y = x;
                        while (y > 0 && equal(vec[i][x], vec[i][y - 1])) y--;
                        now -= (x - y + 1);
                        for (int t = y; t <= x; t++) f[rt][vec[i][t]] = now + 1;
                        x = y;
                    }
                }
                pos -= vec[i].size();
            }
        }

        read(m);
        while (m--) {
            int s, t, ox, oy, r;
            read(s), read(t), read(ox), read(oy), read(r);
            write((int)(f[s][t] <= r));
        }
    }
}

signed main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    read(c);
    if (c == 1) return Sub1::solve(), 0;
    if (c == 2) return Sub2::solve(), 0;
    return Sub3::solve(), 0;
    return 0;
}