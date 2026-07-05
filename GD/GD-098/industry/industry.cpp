#include <bits/stdc++.h>
using namespace std;
using LL = long long;
using LLL = __int128;
mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());
namespace FastIO {
    char gc() {
        static char buf[1 << 20], *p1, *p2;
        if (p1 == p2) p1 = buf, p2 = buf + fread(buf, 1, 1 << 20, stdin);
        return p1 == p2 ? EOF : *(p1++);
    }
    template <typename T> void read(T &x) {
        char ch; bool op = 0; x = 0;
        do ch = gc(), op |= ch == '-'; while (ch < '0' || ch > '9');
        do x = x * 10 + ch - 48, ch = gc(); while (ch >= '0' && ch <= '9');
        if (op) x = -x;
    }
    template <typename T, typename ...U> void read(T &x, U &...y) { read(x), read(y...); }
    char readch() {
        char ch;
        do ch = gc(); while (ch <= 32 || ch >= 127);
        return ch;
    }
    template <typename T> void write(T x, char ed = '\n') {
        static int stk[64]; int tp = 0;
        if (x < 0) putchar('-'), x = -x;
        do stk[++tp] = x % 10, x /= 10; while (x);
        for (; tp; --tp) putchar(stk[tp] + 48);
        putchar(ed);
    }
    template <typename T, typename ...U> void write(T x, U ...y) { write(x, ' '), write(y...); }
}
using namespace FastIO; 

const int MAXN = 1e5+5;
int n, q;
vector<int> to[MAXN];
int fa[MAXN], siz[MAXN], hvy[MAXN], dep[MAXN];
int dfn[MAXN], top[MAXN], cnt;

void dfs1(int x) {
    dep[x] = dep[fa[x]] + 1;
    siz[x] = 1, hvy[x] = 0;
    for (int y : to[x]) {
        if (y == fa[x]) continue;
        fa[y] = x;
        dfs1(y);
        siz[x] += siz[y];
        if (siz[y] > siz[hvy[x]]) hvy[x] = y;
    }
}

void dfs2(int x) {
    dfn[x] = ++cnt;
    if (!top[x]) top[x] = x;
    if (!hvy[x]) return;
    top[hvy[x]] = top[x];
    dfs2(hvy[x]);
    for (int y : to[x]) {
        if (y == fa[x] || y == hvy[x]) continue;
        dfs2(y);
    }
}

int lca(int x, int y) {
    while (top[x] != top[y]) dep[top[x]] >= dep[top[y]] ? x = fa[top[x]] : y = fa[top[y]];
    return dep[x] < dep[y] ? x : y;
}

namespace sub1 {
    void solve() {
        int rt = -1;
        for (int i = 1; i <= n; ++i) {
            if ((int)to[i].size() == n - 1) {
                rt = i; break;
            }
        }
        while (q--) {
            int S, T, ox, oy, r;
            read(S, T, ox, oy, r);
            if (ox == 0 && oy == 0) {
                if (r == 1) {

                } else if (r == 2) {

                } else {
                    
                }
            }
        }
    }
}

namespace sub2 {
    int ht[MAXN], rk[MAXN], cnt[MAXN], num;
    vector<int> vh[MAXN];
    basic_string<int> str[MAXN];
    void dfs3(int x, int fa) {
        ht[x] = 1;
        for (int y : to[x]) {
            if (y == fa) continue;
            dfs3(y, x);
            ht[x] = max(ht[x], ht[y] + 1);
        }
    }
    void solve(int rt, int u, int k) {
        dfs3(rt, 0);
        num = 0;
        for (int i = 1; i <= n; ++i) rk[i] = 0, cnt[i] = 0;
        for (int i = 1; i <= ht[rt]; ++i) vh[i].clear();
        for (int x = 1; x <= n; ++x) vh[ht[x]].push_back(x);
        for (int i = 1; i <= ht[rt]; ++i) {
            for (int x : vh[i]) {
                str[x].clear();
                for (int y : to[x]) {
                    if (ht[y] > ht[x]) continue;
                    str[x].push_back(rk[y]);
                }
                sort(str[x].begin(), str[x].end(), greater<int>());
            }
            sort(vh[i].begin(), vh[i].end(), [&](int x, int y) { return str[x] < str[y]; });
            int pre = 0;
            for (int x : vh[i]) {
                rk[x] = num += !pre || str[x] != str[pre];
                pre = x;
            }
        }
        for (int i = 1; i <= n; ++i) ++cnt[rk[i]];
        int s = 1;
        for (int i = rk[u] + 1; i <= rk[rt]; ++i) s += cnt[i];
        write((int)(s <= k));
    }
}

int main() {
    assert(freopen("industry.in", "r", stdin));
    assert(freopen("industry.out", "w", stdout));
    int C; read(C);
    read(n);
    for (int i = 1, u, v; i < n; ++i) {
        read(u, v);
        to[u].push_back(v);
        to[v].push_back(u);
    }
    dfs1(1);
    dfs2(1);
    read(q);
    if (C == 1) {
        sub1::solve();
        return 0;
    }
    while (q--) {
        int S, T, ox, oy, r;
        read(S, T, ox, oy, r);
        if (r == 1) {
            if (ox ^ oy) write(1);
            else if (ox == 0) write((int)(S == T));
            else write(dep[S] + dep[T] - dep[lca(S, T)] * 2);
        } else if (ox == 0 && oy == 0) {
            sub2::solve(S, T, r);
        }
    }
    return 0;
}