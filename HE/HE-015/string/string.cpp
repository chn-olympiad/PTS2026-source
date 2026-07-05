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

const int NR = 210;
const int KR = 3e3 + 10;
int n, k;
char s[NR], t[NR];

void work1()
{
    string ss = "";
    for (int i = 1; i <= n; i ++)
    {
        ss += (char)s[i];
    }
    bool flag = false;
    for (int len = n; len <= 15; len ++)
    {
        if (flag) break;
        for (int S = 0; S < (1 << len); S ++)
        {
            string tt = "";
            for (int i = 1; i <= len; i ++)
            {
                tt += (char)('0' + ((S >> (i - 1)) & 1));
            }
            int cnt = 0;
            int app = 0;
            for (int l = 1; l <= len; l ++)
            {
                for (int r = l; r <= len; r ++)
                {
                    string subt = tt.substr(l - 1, r - l + 1);
                    if (subt < ss) cnt ++;
                    if (subt == ss) app = 1;
                }
            }
            if (cnt == k && app)
            {
                flag = true;
                cout << tt << endl;
                break;
            }
        }
    }
    if (!flag) puts("Impossible");
}

int w[NR], v[NR];
int f[KR], g[KR];

void work2()
{
    k -= (n * (n + 1) / 2 - 1);
    if (k < 0)
    {
        puts("Impossible");
        return;
    }
    printf("%s", s + 1);
    for (int i = 1; i < n; i ++)
    {
        w[i] = i * (i + 1) / 2;
        v[i] = i + 1;
    }
    memset(f, 0x3f, sizeof(int) * (k + 5));
    f[0] = 0;
    memset(g, 0, sizeof(int) * (k + 5));
    for (int i = 1; i < n; i ++)
    {
        for (int j = w[i]; j <= k; j ++)
        {
            if (f[j - w[i]] + v[i] < f[j])
            {
                f[j] = f[j - w[i]] + v[i];
                g[j] = i;
            }
        }
    }
    int mn = 1e9, post = 0;
    for (int tt = 0; tt * (n - 1) <= k; tt ++)
    {
        if (tt + f[k - tt * (n - 1)] < mn)
        {
            mn = tt + f[k - tt * (n - 1)];
            post = tt;
        }
    }
    k -= post * (n - 1);
    while (post --)
    {
        putchar('0');
    }
    int x = k;
    while (x > 0)
    {
        int cur = g[x];
        putchar('1');
        int tcur = cur;
        while (tcur --)
        {
            putchar('0');
        }
        x -= w[cur];
    }
    puts("");
}

int main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int C = read(), T = read();
    while (T --)
    {
        n = read(), k = read();
        scanf(" %s", s + 1);
        if (C <= 3)
        {
            work1();
            continue;
        }
        if (C <= 6)
        {
            work2();
        }
    }
    return 0;
}