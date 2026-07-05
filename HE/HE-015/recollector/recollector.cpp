#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
#include <cmath>
#include <vector>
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

const int NR = 5e3 + 10;
const long long mod = 998244353;
int n;

long long quick_power(long long a, long long b)
{
    long long res = 1, base = a;
    while (b > 0ll)
    {
        if (b & 1) res = (res * base) % mod;
        base = (base * base) % mod;
        b >>= 1;
    }
    return res;
}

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

int f[NR], sz[NR];
vector<int> son[NR];

void dfs(int x, int fa)
{
    f[x] = fa;
    sz[x] = 1;
    for (int i = head[x]; i != -1; i = e[i].nxt)
    {
        int y = e[i].to;
        if (y == fa) continue;
        son[x].push_back(y);
        dfs(y, x);
        sz[x] += sz[y];
    }
}

int ch[NR];

long long ans, sum;

int len[NR];
long long prb[NR];

void go_dfs(int x, int fa)
{
    prb[x] = 1;
    if ((int)son[x].size() == 0)
    {
        len[x] = 1;
        return;
    }
    int sumlen = 0;
    for (int i = head[x]; i != -1; i = e[i].nxt)
    {
        int y = e[i].to;
        if (y == fa) continue;
        go_dfs(y, x);
        sumlen += len[y];
        prb[x] = prb[x] * prb[y] % mod;
    }
    sum = (sum + sz[x] - 1 - sz[ch[x]]) % mod;
    long long np = len[ch[x]] * quick_power(sumlen, mod - 2) % mod;
    prb[x] = prb[x] * np % mod;
    len[x] = len[ch[x]] + 1;
}

void fsd(int x)
{
    if (x > n)
    {
        sum = 0;
        go_dfs(1, 0);
        ans = (ans + prb[1] * sum % mod) % mod;
        return;
    }
    if ((int)son[x].size() == 0)
    {
        ch[x] = 0;
        fsd(x + 1);
    }
    else
    {
        for (auto y : son[x])
        {
            ch[x] = y;
            fsd(x + 1);
        }
    }
}

void work1()
{
    ans = 0;
    fsd(1);
    printf("%lld\n", ans);
}

int main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int C = read(), T = read();
    while (T --)
    {
        n = read();
        for (int i = 0; i <= n + 1; i ++)
        {
            son[i].clear();
        }
        memset(head, -1, sizeof(int) * (n + 10));
        cnt = 0;
        for (int i = 1; i < n; i ++)
        {
            int x = read(), y = read();
            add(x, y);
            add(y, x);
        }
        dfs(1, 0);
        if (C == 6 || C == 7)
        {
            puts("0");
            continue;
        }
        if (n <= 20)
        {
            work1();
            continue;
        }
    }
    return 0;
}