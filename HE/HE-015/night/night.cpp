#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
#include <cmath>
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

const int NR = 1e3 + 10;
int n, m;
int a[NR], b[NR];
int tmp[NR], l, r;
int ch[NR];
bool flag;

void dfs(int x)
{
    if (flag) return;
    if (x > n - m)
    {
        for (int i = 1; i <= m; i ++)
        {
            if (tmp[l + i - 1] != b[i]) return;
        }
        flag = true;
        puts("Yes");
        for (int i = 1; i <= n - m; i ++)
        {
            printf("%d ", ch[i]);
        }
        puts("");
        return;
    }
    ch[x] = 1;
    int mem1 = tmp[l], mem2 = tmp[l + 1];
    tmp[r + 1] = tmp[l] ^ tmp[l + 1];
    l += 2, r += 1;
    dfs(x + 1);
    l -= 2, r -= 1;
    tmp[l] = mem1, tmp[l + 1] = mem2;
    if (flag) return;
    ch[x] = 2;
    mem1 = tmp[r], mem2 = tmp[r - 1];
    tmp[l - 1] = tmp[r] ^ tmp[r - 1];
    r -= 2, l -= 1;
    dfs(x + 1);
    r += 2, l += 1;
    tmp[r] = mem1, tmp[r - 1] = mem2;
    if (flag) return;
}

void work12()
{
    l = 500, r = 500 + n - 1;
    for (int i = 1; i <= n; i ++)
    {
        tmp[l + i - 1] = a[i];
    }
    flag = false;
    dfs(1);
    if (!flag) puts("No");
}

void work3()
{
    int xora = 0;
    for (int i = 1; i <= n; i ++)
    {
        xora ^= a[i];
    }
    if (xora == b[1])
    {
        puts("Yes");
        for (int i = 1; i <= n - m; i ++)
        {
            printf("1 ");
        }
        puts("");
    }
    else
    {
        puts("No");
    }
}

int main()
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int C = read(), T = read();
    while (T --)
    {
        n = read(), m = read();
        for (int i = 1; i <= n; i ++)
        {
            a[i] = read();
        }
        for (int i = 1; i <= m; i ++)
        {
            b[i] = read();
        }
        if (n <= 16 && m <= 16)
        {
            work12();
            continue;
        }
        if (m == 1)
        {
            work3();
            continue;
        }
    }
    return 0;
}