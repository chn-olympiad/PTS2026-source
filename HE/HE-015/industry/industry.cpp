#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
#include <cmath>
#include <utility>
using namespace std;

inline int read()
{
    int f = 1, x = 0;
    char ch = getchar();
    while (ch < '0' || '9' < ch)
    {
        if (ch == '-') f = -1;
        ch = getchar();
    }
    while ('0' <= ch && ch <= '9')
    {
        x = x * 10 + (ch - '0');
        ch = getchar();
    }
    return f * x;
}

const int NR = 1e5 + 10;
int C;
int n;

struct edge
{
    int nxt, to;
} e[NR * 2];

int head[NR], cnt;

void add(int x, int y)
{
    e[++cnt].nxt = head[x];
    e[cnt].to = y;
    head[x] = cnt;
}

__int128 f[NR], sf[NR];
int cntleaf[NR];

void dfs(int x, int fa)
{
    f[x] = sf[x] = cntleaf[x] = 0;
    int leaf = 1;
    for (int i = head[x]; i != -1; i = e[i].nxt)
    {
        int y = e[i].to;
        if (y == fa) continue;
        leaf = 0;
        dfs(y, x);
        sf[x] += sf[y];
        cntleaf[x] += cntleaf[y];
    }
    if (leaf)
    {
        cntleaf[x] = 1;
        return;
    }
    f[x] = sf[x] + cntleaf[x];
    sf[x] += f[x];
}

pair<__int128, int> p[NR];
int rk[2010][2010];

int st[NR][20];
int dep[NR];

void dfs2(int x, int fa)
{
    dep[x] = dep[fa] + 1;
    st[x][0] = fa;
    for (int i = 1; (1 << i) <= dep[x]; i ++)
    {
        st[x][i] = st[st[x][i - 1]][i - 1];
    }
    for (int i = head[x]; i != -1; i = e[i].nxt)
    {
        int y = e[i].to;
        if (y == fa) continue;
        dfs2(y, x);
    }
}

int get_lca(int x, int y)
{
    if (dep[x] < dep[y]) swap(x, y);
    for (int i = 19; i >= 0; i --)
    {
        if ((1 << i) <= dep[x] - dep[y])
        {
            x = st[x][i];
        }
    }
    if (x == y) return x;
    for (int i = 19; i >= 0; i --)
    {
        if (st[x][i] != st[y][i])
        {
            x = st[x][i];
            y = st[y][i];
        }
    }
    return st[x][0];
}

void work2()
{
    dfs2(1, 0);
    int Q = read();
    while (Q --)
    {
        int s = read(), t = read(), ox = read(), oy = read(), r = read();
        if (ox == 0 && oy == 0)
        {
            if (s == t) puts("1");
            else puts("0");
        }
        else if (ox == 0 || oy == 0)
        {
            puts("1");
        }
        else
        {
            int lca = get_lca(s, t);
            int ans = dep[s] + dep[t] - dep[lca] - dep[st[lca][0]];
            printf("%d\n", ans);
        }
    }
}

int main()
{
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    C = read();
    n = read();
    memset(head, -1, sizeof(int) * (n + 5));
    for (int i = 1; i < n; i ++)
    {
        int x = read(), y = read();
        add(x, y);
        add(y, x);
    }
    if (C == 2)
    {
        work2();
        return 0;
    }
    for (int i = 1; i <= n; i ++)
    {
        dfs(i, 0);
        //printf("root = %d\n", i);
        for (int x = 1; x <= n; x ++)
        {
            //printf("f[%d] = %lld\n", x, f[x]);
            p[x] = make_pair(f[x], x);
        }
        sort(p + 1, p + n + 1, [](pair<__int128, int> A, pair<__int128, int> B)
        {
            if (A.first != B.first) return A.first > B.first;
            return A.second < B.second;
        });
        int lst = 1;
        for (int j = 1; j <= n; j ++)
        {
            if (p[j].first != p[lst].first) lst = j;
            rk[i][p[j].second] = lst;
            //printf("rk[%d][%d] = %d\n", i, p[j].second, rk[i][p[j].second]);
        }
    }
    int Q = read();
    while (Q --)
    {
        int s = read(), t = read(), ox = read(), oy = read(), r = read();
        if (rk[s][t] <= r) puts("1");
        else puts("0");
    }
    return 0;
}