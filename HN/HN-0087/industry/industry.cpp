#include <bits/stdc++.h>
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
    x = 0; int8_t flg = 1, ch = getchar();
    for (; ch < '0' || ch > '9'; ch = getchar()) ch == '-' && (flg = -1);
    for (; ch >= '0' && ch <= '9'; ch = getchar()) x = (x << 3) + (x << 1) + (ch ^ 48);
    x *= flg;
}
template <typename T, typename... More>
inline void read(T &x, More&... more) {read(x), read(more...);}
inline void print(char ch) {putchar(ch);}
inline void print(const char s[]) {while (*s) putchar(*s ++);}
template<typename T> inline void print(T x)
{
    if (!x) return putchar('0'), void(); if (x < 0) putchar('-'), x = -x;
    while (x) *P4 ++ = x % 10 | 48, x /= 10; while (P4 != Stk) putchar(*-- P4);
}
template <typename T, typename... More>
inline void print(T x, More... more) {print(x), print(more...);}
int cas;
namespace Task1
{
#define N 100005
    int n, m, deg[N];
    inline void main()
    {
        read(n);
        for (int i = 1, u, v; i < n; ++ i) read(u, v), ++ deg[u], ++ deg[v];
        read(m);
        if (n == 2)
        {
            for (int s, t, ox, oy, r; m --;)
            {
                read(s, t, ox, oy, r);
                if (s == t) print(r == n, '\n');
                else
                {
                    if (!ox && !oy) print(1, '\n');
                    else if (ox && !oy) print(r, '\n');
                    else if (!ox && oy) print(r, '\n');
                    else print(r << 1, '\n');
                }
            }
        }
        else
        {
            int rt = 0;
            for (int i = 1; i <= n; ++ i)
                if (deg[i] == n - 1) rt = i;
            for (int s, t, ox, oy, r; m --;)
            {
                read(s, t, ox, oy, r);
                if (s == t) print(1, '\n');
                else if (s == rt || t == rt)
                {
                    if (!ox && !oy) print(r >= 2, '\n');
                    else if (ox && !oy) print(min(r, 2), '\n');
                    else if (!ox && oy) print(min(r, 2), '\n');
                    else print(min(r, 2) << 1, '\n');
                }
                else
                {
                    if (!ox && !oy) print(r >= 3, '\n');
                    else if (ox && !oy) print(min(r, 3), '\n');
                    else if (!ox && oy) print(min(r, 3), '\n');
                    else
                    {
                        if (r == 1) print(3, '\n');
                        else if (r == 2) print(7, '\n');
                        else print(9, '\n');
                    }
                }
            }
        }
    }
#undef N
}
namespace Task2
{
#define N 100005
    struct {int to, next;} e[N << 1];
    int n, m, fa[N][17], tot, head[N], dep[N];
    inline void adde(int u, int v) {e[++ tot] = {v, head[u]}, head[u] = tot;}
    inline void dfs(int u)
    {
        dep[u] = dep[fa[u][0]] + 1;
        for (int i = 1; 1 << i < dep[u]; ++ i) fa[u][i] = fa[fa[u][i - 1]][i - 1];
        for (int i = head[u], v; i; i = e[i].next)
            if ((v = e[i].to) != fa[u][0]) fa[v][0] = u, dfs(v);
    }
    inline int lca(int u, int v)
    {
        if (dep[u] < dep[v]) swap(u, v);
        for (int i = 16; i != -1; -- i)
            if (dep[fa[u][i]] >= dep[v]) u = fa[u][i];
        if (u == v) return u;
        for (int i = 16; i != -1; -- i)
            if (fa[u][i] != fa[v][i]) u = fa[u][i], v = fa[v][i];
        return fa[u][0];
    }
    inline int dist(int u, int v) {return dep[u] + dep[v] - (dep[lca(u, v)] << 1);}
    inline void main()
    {
        read(n);
        for (int i = 1, u, v; i < n; ++ i) read(u, v), adde(u, v), adde(v, u);
        dfs(1), read(m);
        for (int s, t, ox, oy, r; m --;)
        {
            read(s, t, ox, oy, r);
            if (s == t) print(1, '\n');
            else if (!ox && !oy) print(0, '\n');
            else if (ox && !oy) print(1, '\n');
            else if (!ox && oy) print(1, '\n');
            else print(dist(s, t) + 1, '\n');
        }
    }
#undef N
}
namespace Task3
{
#define N 15
    struct {int to, next;} e[N << 1];
    int n, m, tot, head[N], fa[N], rt; ull hs[N][N]; vector<int> a[N][N];
    inline void adde(int u, int v) {e[++ tot] = {v, head[u]}, head[u] = tot;}
    inline ull shift(ull x) {return 796591 * x * x * x + 5078212471 * x * x + 34278997524417739 * x + 1416440323853;}
    inline bool cmp(int u, int v)
    {
        if (hs[rt][u] == hs[rt][v]) return false;
        int p = a[rt][u].size(), q = a[rt][v].size();
        for (int i = 0; i < min(p, q); ++ i)
            if (hs[rt][a[rt][u][i]] != hs[rt][a[rt][v][i]]) return cmp(a[rt][u][i], a[rt][v][i]);
        return p > q;
    }
    inline void dfs(int u)
    {
        hs[rt][u] = 1;
        // if (rt == 1 && u == 1) cerr << a[rt][u][0] << '\n';
        for (int i = head[u], v, x, lst; i; i = e[i].next)
            if ((v = e[i].to) != fa[u])
            {
                fa[v] = u, dfs(v), hs[rt][u] += shift(hs[rt][v]), lst = a[rt][u].size();
                a[rt][u].push_back(v);
                for (int x : a[rt][v]) a[rt][u].push_back(x);
                if (lst) inplace_merge(a[rt][u].begin(), a[rt][u].begin() + lst, a[rt][u].end(), cmp);
            }
    }
    inline void main()
    {
        read(n);
        for (int i = 1, u, v; i < n; ++ i) read(u, v), adde(u, v), adde(v, u);
        for (int i = 1; i <= n; ++ i) rt = i, fa[i] = 0, dfs(i);
        read(m);
        // for (int i = 1; i < n; ++ i) cerr << a[7][7][i - 1] << ' ';
        for (int s, t, r, pos, i; m --;)
        {
            read(s, t, r, r, r);
            if (s == t) {print(1, '\n'); continue;}
            for (i = 0; i < n - 1; ++ i)
                if (a[s][s][i] == t) pos = i;
            while (pos && hs[s][t] == hs[s][a[s][s][pos - 1]]) -- pos;
            print(pos < r - 1, '\n');
        }
    }
#undef N
}
namespace Task4
{
#define N 100005
    struct {int to, next;} e[N << 1];
    int n, m, fa[N], tot, head[N], dep[N], siz[N], son[N];
    inline void adde(int u, int v) {e[++ tot] = {v, head[u]}, head[u] = tot;}
    inline void dfs(int u)
    {
        siz[u] = 1, dep[u] = dep[fa[u]] + 1;
        for (int i = head[u], v; i; i = e[i].next)
            if ((v = e[i].to) != fa[u]) fa[v] = u, dfs(v), siz[v] > siz[son[u]] && (son[u] = v);
        if (n - siz[u] > siz[son[u]]) son[u] = fa[u];
    }
    inline void main()
    {
        read(n);
        for (int i = 1, u, v; i < n; ++ i) read(u, v), adde(u, v), adde(v, u);
        dfs(1), read(m);
        for (int s, t, ox, oy, r; m --;)
        {
            read(s, t, ox, oy, r);
            print(t == son[s], '\n');
        }
    }
#undef N
}
signed main()
{
    file(industry);
    read(cas);
    if (cas == 1) Task1::main();
    else if (cas == 2) Task2::main();
    else if (cas >= 3 && cas <= 4) Task4::main();
    else if (cas >= 5 && cas <= 6) Task3::main();
    return flush(), 0;
}