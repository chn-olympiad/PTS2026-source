//why this test is too hard????
#include <bits/stdc++.h>

using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;
using i128 = __int128;
using u128 = unsigned __int128;

#define int i64

char x_x;

using vi = std::vector<int> ;
using vI = std::vector<i64> ;
using str = std::string;

namespace io {
    inline int rd() {
        int f = 1, s = 0;
        char c = getchar();
        while (c < '0' || c > '9') {
            if (c == '-') {
                f = -1;
            }
            c = getchar();
        }
        while (c >= '0' && c <= '9') {
            s = (s << 1) + (s << 3) + (c - '0');
            c = getchar();
        }
        return s * f;
    }
    static int cc[91];
    inline void pt(int x, char ch = '\n') {
        if (x < 0) {
            putchar('-');
            x *= -1;
        }
        if (!x) {
            putchar('0');
            putchar(ch);
            return ;
        }
        int tot = 0;
        while (x) {
            cc[++tot] = x % 10 + '0';
            x /= 10;
        }
        for (int i = tot; i; i--) {
            putchar(cc[i]);
        }
        putchar(ch);
    }
    inline void ptstr(str s) {
        for (auto v : s) {
            putchar(v);
        }
    }
};
using io::rd;
using io::pt;
using io::ptstr;

const int mod = 998244353;

inline int qpow(int a, int b) {
    int r = 1;
    for (; b; b >>= 1, a = a * a % mod) if (b & 1) r = r * a % mod;
    return r;
}

int C, t;

int n;
vi e[5005];
using pii = std::pair<int, int> ;
std::vector<pii> x;
int dfn[5005], tot, siz[5005], son[5005];
inline void dfs1(int u, int p = 0) {
    dfn[u] = ++tot, siz[u] = 1;
    for (auto v : e[u]) {
        if (v ^ p) {
            dfs1(v, u), siz[u] += siz[v];
        }
    }
}
int ta = 0, ans = 0;

int vis[5005], ct[5005], l[5005];

inline void dfs2(int u, int p = 0) {
    l[u] = 1;
    bool fg = 0;
    for (auto v : e[u]) {
        if (v ^ p) {
            fg = 1;
            dfs2(v, u);
        }
    }
    if (fg)
    l[u] += l[son[u]];
}

inline void wk() {
    for (int i = 1; i <= n; i++) {
        ct[i] = 0;
    }
    for (int i = 0; i < x.size(); i++) {
        if (vis[i]) {
            ct[x[i].first]++;
            son[x[i].first] = x[i].second;
        }
    }
    for (int i = 1; i <= n; i++) {
        if (ct[i] > 1) {
            return ;
        }
        if (e[i].size() == 1 && i != 1) {
            continue;
        }
        if (ct[i] < 1) {
            return ;
        }
    }
    // for (int i = 0; i < x.size(); i++) {
    //     if (vis[i]) {
    //         std::cerr << x[i].first << ' ' << x[i].second << '\n';
    //     }
    // }
    // std::cerr << '\n';
    dfs2(1);
    int tp = 1, tt = 1;
    for (int i = 1; i <= n; i++) {
        int sm = 0;
        bool ff = 0;
        for (auto v : e[i]) {
            if (dfn[v] > dfn[i]) {
                ff = 1;
                sm += l[v];
            }
        }
        if (ff) {
            (tp *= sm % mod) %= mod;
            (tt *= l[son[i]]) %= mod;
        }
    }
    int nw = 0;
    for (int i = 0; i < x.size(); i++) {
        if (!vis[i])
        (nw += siz[x[i].second]) %= mod;
    }
    // std::cerr << "CASE: " << tt * nw << ' ' << tp << '\n';
    (ans += tt * nw % mod * qpow(tp, mod - 2) % mod) %= mod;
}

inline void dfs(int u) {
    if (u >= x.size()) {
        wk();
        return ;
    }
    vis[u] = 0;
    dfs(u + 1);
    vis[u] = 1;
    dfs(u + 1);
}

inline void solve() {
    n = rd();
    for (int i = 1; i <= n; i++) {
        e[i].clear();
        siz[i] = 0;
    }
    x.clear();
    tot = 0;
    ta = ans = 0;
    ta = 0;
    vi in(n + 1);
    for (int i = 1, u, v; i < n; i++) {
        u = rd(), v = rd();
        x.emplace_back(u, v);
        e[u].emplace_back(v), e[v].emplace_back(u);
        in[u]++, in[v]++;
    }
    if (*max_element(in.begin(), in.end()) <= 2) {
        pt(0);
        return ;
    } else {
        dfs1(1);
        for (auto &i : x) {
            if (dfn[i.first] > dfn[i.second]) {
                std::swap(i.first, i.second);
            }
        }
        dfs(0);
        pt(ans);
    }
}

char y_y;

class __ {
    public:
    ~__() {
        std::cerr << clock() * 1.0 / CLOCKS_PER_SEC << "Sec\n";
        std::cerr << std::abs(&x_x - &y_y) / 1024. / 1024. << "MiB\n";
    }
}_;

signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);

    // std::ios::sync_with_stdio(false);
    // std::cin.tie(nullptr), std::cout.tie(nullptr);

    C = rd(), t = rd();

    while (t--) {
        solve();
    }

    return (0 ^ 0);
}