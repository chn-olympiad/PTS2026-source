#include <bits/stdc++.h>

using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;
using i128 = __int128;
using u128 = unsigned __int128;

using vi = std::vector<int> ;
using vI = std::vector<i64> ;
using str = std::string;
#define pub push_back
#define all(p) p.begin(), p.end()

#define int i64

char x_x;

namespace io {
    #define gc getchar
    #define pc putchar
    inline int rd() {
        int s = 0, f = 1;
        char c = gc();
        while (c < '0' || c > '9') {
            if (c == '-') {
                f = -1;
            }
            c = gc();
        }
        while (c >= '0' && c <= '9') {
            s = (s << 1) + (s << 3) + (c - '0');
            c = gc();
        }
        return s * f;
    }
    static int cc[91];
    inline void pt(int x, char ch = '\n') {
        if (x < 0) {
            pc('-'), x *= -1;
        }
        if (!x) {
            pc('0'), pc(ch);
            return ;
        }
        int tot = 0;
        while (x) {
            cc[++tot] = x % 10 + '0';
            x /= 10;
        }
        for (int i = tot; i; i--) {
            pc(cc[i]);
        }
        pc(ch);
    }
    inline void ptstr(str s) {
        for (auto v : s) {
            pc(v);
        }
    }
}
using io::rd;
using io::pt;
using io::ptstr;

constexpr int N = 1e5 + 5;

int C, n, m;
vi e[N];
int fa[N];
int vis[N];
int dfn[N], st[22][N], tot;

inline int Min(int x, int y) {
    return (dfn[x] < dfn[y] ? x : y);
}

int dep[N], siz[N];

inline void dfs(int u, int p = 0) {
    st[0][dfn[u] = ++tot] = p;
    dep[u] = dep[p] + 1, siz[u] = 1;
    fa[u] = p;
    for (auto v : e[u]) {
        if (v ^ p) {
            dfs(v, u);
            siz[u] += siz[v];
        }
    }
}
inline void stt() {
    for (int i = 1; i <= 20; i++) {
        for (int j = 1; j + (1 << (i - 1)) <= n; j++) {
            st[i][j] = Min(st[i - 1][j], st[i - 1][j + (1 << (i - 1))]);
        }
    }
}
inline int lca(int u, int v) {
    if (u == v) {
        return u;
    }
    if ((u = dfn[u]) > (v = dfn[v])) {
        std::swap(u, v);
    }
    int d = std::__lg(v - (++u) + 1);
    return Min(st[d][u], st[d][v - (1ll << d) + 1]);
}

inline void gt(int s, int t, vi&ans) {
    ans.clear();
    int tp = s;
    while (tp) {
        vis[tp] = 1;
        tp = fa[tp];
    }
    tp = t;
    while (tp) {
        ans.pub(tp);
        if (vis[tp]) {
            break;
        }
        tp = fa[tp];
    }
    int tt = s;
    while (tt != tp) {
        ans.pub(tt);
        vis[tt] = 0;
        tt = fa[tt];
    }
    while (tt) {
        vis[tt] = 0;
        tt = fa[tt];
    }
}
int deg[N];

struct nd {
    vi tp;
} aa[N];
bool operator >(const nd&x, const nd&y) {
    int p = std::min(x.tp.size(), y.tp.size());
    for (int i = 0; i < p; i++) {
        if (x.tp[i] ^ y.tp[i]) {
            return x.tp[i] < y.tp[i];
        }
    }
    return x.tp.size() > y.tp.size();
}

inline void dfs1(int u, int p = 0) {
    dep[u] = dep[p] + 1;
    auto &nw = aa[u].tp;
    nw.clear();
    bool fg = 1;
    for (auto v : e[u]) {
        if (v ^ p) {
            dfs1(v, u);
            for (auto ii : aa[v].tp) {
                if (nw.size() < 169 || ii - 1 < nw.back()) {
                    nw.insert(std::lower_bound(all(nw), ii - 1), ii - 1);
                }
                if (nw.size() < 169 || ii < nw.back()) {
                    nw.insert(std::lower_bound(all(nw), ii), ii);
                }
            }
            fg = 0;
        }
    }
    if (fg) {
        nw.push_back(0);
    }
}


signed main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);

    C = rd(), n = rd();
    for (int i = 1, u, v; i < n; i++) {
        u = rd(), v = rd();
        e[u].pub(v), e[v].pub(u);
        deg[u]++, deg[v]++;
    }
    m = rd();
    dfs(1);
    stt();
    if (C == 1) {
        int rt = 0;
        for (int i = 1; i <= n; i++) {
            if (deg[i] > 1) {
                rt = i;
            }
        }
        for (int i = 1, s, t, ox, oy, r; i <= m; i++) {
            s = rd(), t = rd(), ox = rd(), oy = rd(), r = rd();
            vi ss, tt;
            if (!ox) {
                ss.pub(s);
            } else {
                gt(s, t, ss);
            }
            if (!oy) {
                tt.pub(t);
            } else {
                gt(s, t, tt);
            }
            int ct = 0;
            for (auto x : ss) {
                for (auto y : tt) {
                    int ff;
                    if (x == rt) {
                        if (y == rt) {
                            ff = 1;
                        } else {
                            ff = 2;
                        }
                    } else {
                        if (y == rt) {
                            ff = 2;
                        } else if (y == x) {
                            ff = 1;
                        } else {
                            ff = 3;
                        }
                    }
                    if (ff <= r) {
                        ct++;
                    }
                }
            }
            pt(ct);
        }
        return 0;
    } else if (C == 2) { 
        for (int i = 1, s, t, ox, oy, r; i <= m; i++) {
            s = rd(), t = rd(), ox = rd(), oy = rd(), r = rd();
            if (ox == 1 && oy == 1) {
                pt(dep[s] + dep[t] - 2 * dep[lca(s, t)] + 1);
            } else if (ox == 0 && oy == 0) {
                pt((s == t));
            } else {
                pt(1);
            }
        }
        return 0;
    }
    for (int i = 1, s, t, ox, oy, r; i <= m; i++) {
        s = rd(), t = rd(), ox = rd(), oy = rd(), r = rd();
        if (ox || oy) {
            ptstr("It's too hard.\n");
            continue;
        }
        if (r == n) {
            pt(1);
            continue;
        }
        dfs1(s);
        int ct = 1;
        for (int j = 1; j <= n; j++) {
            if (aa[j] > aa[t]) {
                ct++;
                if (ct > r) {
                    break;
                }
            }
        }
        if (i == 314) {
            std::cerr << n << ' ' << ct << ' ' << s << ' ' << t << ' ' << r << '\n';
        }
        if (ct <= r) {
            pt(1);
        } else {
            pt(0);
        }
    }

    return (0 ^ 0);
}

char y_y;
class __ {
    public: 
    ~__() {
        std::cerr << clock() * 1.0 / CLOCKS_PER_SEC << "Sec\n";
        std::cerr << std::abs(&x_x - &y_y) / 1024. / 1024. << "Mib\n";
    }
}_;