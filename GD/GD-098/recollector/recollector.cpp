#include <bits/stdc++.h>
using namespace std;
using LL = long long;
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
    template <typename T> void write(T x, char ed = '\n') {
        static int stk[100]; int tp = 0;
        if (x < 0) putchar('-'), x = -x;
        do stk[++tp] = x % 10, x /= 10; while (x);
        for (; tp; --tp) putchar(stk[tp] + 48);
        putchar(ed);
    }
    template <typename T, typename ...U> void write(T x, U ...y) { write(x, ' '), write(y...); }
}

using namespace FastIO;
const int mod = 998244353;
inline int fplus(int x, int y) { return x + y >= mod ? x + y - mod : x + y; }
inline int Fplus(int &x, int y) { return x = fplus(x, y); }
inline int fminus(int x, int y) { return x < y ? x + mod - y : x - y; }
inline int Fminus(int &x, int y) { return x = fminus(x, y); }
int qpow(int x, int y) {
    LL s = 0, v = x;
    for (; y; y >>= 1, v = v * v % mod)
        if (y & 1) s = s * v % mod;
    return int(s);
}

const int MAXN = 5005;
int inv[MAXN];
void init() {
    int n = 5000;
    inv[1] = 1;
    for (int i = 2; i <= n; ++i) inv[i] = (LL)(mod - mod / i) * inv[mod % i] % mod;
}

/*
f(u, l) u 子树，重链长度为 l
p(u, l) u 子树，重链长度为 l 且 是重儿子
G_u(x) = \prod F_v(x)

*/


int n, fa[MAXN], ht[MAXN], siz[MAXN]; vector<int> son[MAXN];
vector<int> f[MAXN], g[MAXN], gl[MAXN], gr[MAXN];


void dfs0(int x) {
    ht[x] = 1, siz[x] = 1;
    if (fa[x]) son[x].erase(find(son[x].begin(), son[x].end(), fa[x]));
    for (int y : son[x]) {
        fa[y] = x, dfs0(y);
        ht[x] = max(ht[x], ht[y] + 1);
        siz[x] += siz[y];
    }
}

vector<int> mul(const vector<int> &f, const vector<int> &g) {
    vector<int> res(f.size() + g.size() - 1, 0);
    for (int i = 0; i < (int)f.size(); ++i)
        for (int j = 0; j < (int)g.size(); ++j)
            res[i + j] = (res[i + j] + (LL)f[i] * g[j]) % mod;
    return res;
}

int ans;

void dfs1(int x) {
    // write(x, ht[x], siz[x]);
    f[x].clear(); g[x].clear();
    gl[x].clear(); gr[x].clear();
    if (son[x].empty()) return f[x] = {0, 1}, void();
    for (int y : son[x]) dfs1(y);
    int ss = son[x].size();
    gl[son[x][0]] = gr[son[x][ss - 1]] = {1};
    for (int i = 1; i < ss; ++i) {
        int y = son[x][i], z = son[x][i - 1];
        gl[y] = mul(gl[z], f[z]);
    }
    for (int i = ss - 2; ~i; --i) {
        int y = son[x][i], z = son[x][i + 1];
        gr[y] = mul(gr[z], f[z]);
    }
    f[x].assign(ht[x] + 1, 0);
    for (int y : son[x]) {
        g[y] = mul(gl[y], gr[y]);
        int cur = 1;
        for (int i = 0; i < (int)f[y].size(); ++i) {
            int pyi = 0;
            for (int k = 0; k < (int)g[y].size(); ++k)
                pyi = (pyi + (LL)g[y][k] * inv[i + k]) % mod;
            pyi = (LL)pyi * f[y][i] % mod * i % mod;
            Fplus(f[x][i + 1], pyi);
            Fminus(cur, pyi);
        }
        // write(y, cur);
        ans = (ans + (LL)siz[y] * cur) % mod;
    }
    for (int y : son[x]) {
        f[y].clear(); f[y].shrink_to_fit();
        gl[y].clear(); gl[y].shrink_to_fit();
        gr[y].clear(); gr[y].shrink_to_fit();
        g[y].clear(); g[y].shrink_to_fit();
    }
}

void mian() {
    read(n);
    for (int i = 1; i <= n; ++i) son[i].clear();
    for (int i = 1; i < n; ++i) {
        int u, v; read(u, v);
        son[u].push_back(v);
        son[v].push_back(u);
    }
    dfs0(1);
    ans = 0;
    dfs1(1);
    write(ans);
}

int main() {
    assert(freopen("recollector.in", "r", stdin));
    assert(freopen("recollector.out", "w", stdout));
    int C, T; read(C, T);
    init();
    while (T--) mian();
    return 0;
}