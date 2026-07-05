#include <bits/stdc++.h>
#define ll long long
#define rep(i, l, r) for (int i = (l); i <= (r); ++i)
#define per(i, r, l) for (int i = (r); i >= (l); --i)
#define fs first
#define sc second
#define ls (u << 1)
#define rs (u << 1 | 1)
#define mid ((l + r) >> 1)
#define lc ls, l, mid
#define rc rs, mid + 1, r
#define gc getchar
#define pc putchar

using namespace std;
using pii = pair<int, int>;

const int maxn = 5e3 + 10;
const int mod = 0x3b800001;
const bool multidata = 1;

template<typename T = int>
T read() {
    T x = 0; int f = 1;
    char c = gc();
    while (c < '0' || c > '9') {
        if (c == '-') f = -f;
        c = gc();
    }
    while (c >= '0' && c <= '9') {
        x = x * 10 + c - '0';
        c = gc();
    }
    return x * f;
}

template<typename T = int>
void write(T x) {
    if (x < 0) pc('-'), x = -x;
    if (x >= 10) write(x / 10);
    pc(x % 10 + '0');
}

int Tid;
int n;
vector<int> tr[maxn];
int siz[maxn], up[maxn];
int f[maxn][maxn], g[maxn][maxn];
int pre[maxn], npre[maxn], preg[maxn], npreg[maxn], suf[maxn][maxn], sufg[maxn][maxn];
int ps[maxn], ss[maxn];

void add(int &x, int y) {
    x += y;
    if (x >= mod) x -= mod;
}

int power(int a, int b, int p = mod) {
    int t = 1;
    while (b) {
        if (b & 1) t = (ll) t * a % p;
        a = (ll) a * a % p, b >>= 1;
    }
    return t;
}

int inv[maxn];
int runtime;

void dfs(int u, int fa) {
    siz[u] = 1;
    up[u] = 0;
    int st = 0;
    vector<int> son; son.push_back(0);
    for (int v : tr[u]) {
        if (v == fa) continue;
        dfs(v, u);
        siz[u] += siz[v];
        up[u] = max(up[u], up[v]);
        son.push_back(v), ++st;
    }
    ++up[u];
    son.push_back(0);
    if (!st) {
        f[u][1] = 1;
        return;
    }
    suf[st + 1][0] = 1;
    int cur = 0;
    ss[st + 1] = 0;
    per(p, st, 1) {
        int v = son[p];
        per(j, cur, 0) rep(i, 1, up[v]) {
            add(sufg[p][i + j], (ll) f[v][i] * sufg[p + 1][j] % mod);
            add(sufg[p][i + j], (ll) g[v][i] * suf[p + 1][j] % mod);
            add(suf[p][i + j], (ll) f[v][i] * suf[p + 1][j] % mod);
        }
        cur += up[v];
        ss[p] = cur;
    }
    pre[0] = 1;
    cur = 0;
    rep(p, 1, st) {
        int v = son[p];
        vector<int> qwq (ps[p - 1] + ss[p + 1] + 1), qwqg (ps[p - 1] + ss[p + 1] + 1);
        rep(x, 0, ps[p - 1]) rep(y, 0, ss[p + 1]) {
            add(qwq[x + y], (ll) pre[x] * suf[p + 1][y] % mod);
            add(qwqg[x + y], (ll) pre[x] * sufg[p + 1][y] % mod);
            add(qwqg[x + y], (ll) preg[x] * suf[p + 1][y] % mod);
        }
        rep(t, 0, ps[p - 1] + ss[p + 1]) {
            rep(x, 1, up[v]) {
                int p = (ll) x * inv[t + x] % mod, q = (ll) p * f[v][x] % mod;
                add(f[u][x + 1], (ll) qwq[t] * q % mod);
                add(g[u][x + 1], (ll) qwqg[t] * q % mod);
                add(g[u][x + 1], (ll) qwq[t] * p % mod * g[v][x] % mod);
                add(g[u][x + 1], (ll) (siz[u] - siz[v] - 1) * qwq[t] % mod * q % mod);
            }
        }
        per(j, cur, 0) rep(i, 1, up[v]) {
            add(npreg[i + j], (ll) f[v][i] * preg[j] % mod);
            add(npreg[i + j], (ll) g[v][i] * pre[j] % mod);
            add(npre[i + j], (ll) f[v][i] * pre[j] % mod);
        }
        cur += up[v];
        rep(j, 0, cur) pre[j] = npre[j], preg[j] = npreg[j], npre[j] = npreg[j] = 0;
        ps[p] = cur;
    }
    rep(i, 0, st + 1) rep(j, 0, cur) pre[j] = preg[j] = suf[i][j] = sufg[i][j] = 0;
}

void fake_main(int cid) {
    n = read();
    rep(i, 1, n - 1) {
        int u = read(), v = read();
        tr[u].push_back(v);
        tr[v].push_back(u);
    }
    dfs(1, 0);
    int s = 0;
    rep(i, 1, n) add(s, g[1][i]);
    write(s), pc('\n');
    rep(i, 1, n) {
        tr[i].clear();
        rep(j, 0, up[i]) f[i][j] = g[i][j] = 0;
    }
}

signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    rep(i, 1, maxn - 1) inv[i] = power(i, mod - 2);
    Tid = read();
    int T = multidata ? read() : 1;
    rep(id, 1, T) fake_main(id);
    return 0;
}

/*
好吧，看上去这个题非常的简单。让我们设 f[u][i] 表示 u 在长为 i 的重链中，子树的答案
那么考虑 v 分别是 j1~jp，让我们直接树上背包
*/
