#include <bits/stdc++.h>
#define N 5005
#define mod 998244353
#define fi first
#define se second
#define ll long long
#define ull unsigned ll
#define pii pair<int, int>
using namespace std;
static char buf[1048576], obuf[1048576], Stk[40], *P1 = buf, *P2 = buf, *P3 = obuf, *P4 = Stk;
#define getchar() P1 == P2 && (P2 = (P1 = buf) + fread(buf, 1, 1048576, stdin), P1 == P2) ? EOF : *P1 ++
#define putchar(c) (P3 - obuf < 1048576) ? (*P3 ++ = c) : (fwrite(obuf, 1048576, 1, stdout), P3 = obuf, *P3 ++ = c)
#define flush() fwrite(obuf, P3 - obuf, 1, stdout)
#define file(s) freopen(#s".in", "r", stdin), freopen(#s".out", "w", stdout)
template <typename T> inline void read(T &x)
{
    x = 0; int8_t flag = 1, ch = getchar();
    for (; ch < '0' || ch > '9'; ch = getchar()) ch == '-' && (flag = -1);
    for (; ch >= '0' && ch <= '9'; ch = getchar()) x = (x << 3) + (x << 1) + (ch ^ 48);
    x *= flag;
}
template<typename T, typename... More>
inline void read(T &x, More&... more) {read(x), read(more...);}
inline void print(char c) {putchar(c);}
template <typename T> inline void print(T x)
{
    if (!x) return putchar('0'), void(); if (x < 0) putchar('-'), x = -x;
    while (x) *P4 ++ = x % 10 | 48, x /= 10; while (P4 != Stk) putchar(*-- P4);
}
template<typename T, typename... More>
inline void print(T x, More... more) {print(x), print(more...);}
template <typename T> inline bool ckmax(T &x, T y) {return x < y && (x = y, true);}
template <typename T> inline bool ckmin(T &x, T y) {return y < x && (x = y, true);}
struct {int to, next;} e[N << 1];
int cas, T, n, tot, inv[N], head[N], siz[N], f[N][N], len[N], g[N][N], tg[N], p[N];
inline void adde(int u, int v) {e[++ tot] = {v, head[u]}, head[u] = tot;}
inline void Add(int &x, int y) {(x += y) >= mod && (x -= mod);}
inline void Sub(int &x, int y) {(x -= y) < 0 && (x += mod);}
inline int add(int x, int y) {return (x += y) >= mod ? x - mod : x;}
inline int sub(int x, int y) {return (x -= y) < 0 ? x + mod : x;}
inline int qpow(int x, int k) {int res = 1; for (; k; k >>= 1, x = 1ll * x * x % mod) k & 1 && (res = 1ll * res * x % mod); return res;}
inline void dfs(int u, int fa)
{
    if (u != 1 && !e[head[u]].next) return siz[u] = 1, f[u][1] = 1, len[u] = 1, void();
    g[u][0] = 1, len[u] = 1;
    for (int i = head[u], v, x, y; i; i = e[i].next)
        if ((v = e[i].to) != fa)
        {
            dfs(v, u), ckmax(len[u], len[v] + 1);
            // cerr << u << ' ' << v << '\n';
            // if (u == 1 && v == 2) cerr << f[v][2] << ' ' << g[1] << ' ' << g[3] << '\n';
            memcpy(tg, g[u], siz[u] + 1 << 2), memset(g[u], 0x00, siz[u] + len[v] + 1 << 2);
            for (x = 0; x <= siz[u]; ++ x)
                for (y = 1; y <= len[v]; ++ y)
                    Add(g[u][x + y], 1ll * tg[x] * f[v][y] % mod);
            siz[u] += siz[v];
        }
    // if (u == 1) cerr << g[1] << ' ' << g[2] << ' ' << g[3] << '\n';
    for (int i = head[u], v, x, y, iv, o; i; i = e[i].next)
        if ((v = e[i].to) != fa)
        {
            // if (u != 2 || v != 5) continue;
            memcpy(tg, g[u], siz[u] + 1 << 2), iv = qpow(f[v][len[v]], mod - 2), p[v] = 0;
            // cerr << iv << '\n';
            for (x = siz[u] - siz[v]; x != -1; -- x)
                if (tg[x + len[v]])
                {
                    o = 1ll * tg[x + len[v]] * iv % mod;
                    for (y = 1; y <= len[v]; ++ y)
                    {
                        Sub(tg[x + y], 1ll * o * f[v][y] % mod);
                        // cerr << y << '\n';
                        Add(p[v], 1ll * o * f[v][y] % mod * x % mod * inv[x + y] % mod);
                        Add(f[u][y + 1], 1ll * o * f[v][y] % mod * y % mod * inv[x + y] % mod);
                    }
                }
            // cerr << v << ' ' << p[v] << '\n';
        }
    ++ siz[u];
}
inline void solve()
{
    read(n);
    for (int i = 1, u, v; i < n; ++ i) read(u, v), adde(u, v), adde(v, u);
    dfs(1, 0); int ans = 0;
    for (int i = 2; i <= n; ++ i) Add(ans, 1ll * p[i] * siz[i] % mod);
    print(ans, '\n');
    for (int u = 1, i; u <= n; ++ u) memset(f[u] + 1, 0x00, siz[u] << 2), memset(g[u] + 1, 0x00, siz[u] << 2);
    memset(head + 1, 0x00, n << 2), memset(siz + 1, 0x00, n << 2), memset(p + 1, 0x00, n << 2), tot = 0;
    //clear
}
signed main()
{
    file(recollector);
    inv[1] = 1;
    for (int i = 2; i <= 5000; ++ i) inv[i] = 1ll * inv[mod % i] * (mod - mod / i) % mod;
    for (read(cas, T); T --; solve());
    return flush(), 0;
}