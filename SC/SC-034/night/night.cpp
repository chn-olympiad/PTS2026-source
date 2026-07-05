#include<bits/stdc++.h>
using namespace std;

int tid;

const int N = 259;

int n, m, a[N], b[N];

namespace BF
{
    int c[N];
    vector < int > op, ans;
    int fl;
    void dfs(int n)
    {
        if (fl)
            return;
        if (n == m)
        {
            int f = 1;
            for (int i = 1;i <= n;++ i)
                f &= (c[i] == b[i]);
            if (f)
                ans = op, fl = 1;
            return;
        }
        vector < int > tmp(n + 1);
        for (int i = 1;i <= n;++ i)
            tmp[i] = c[i];        
        op.push_back(1);
        for (int i = 3;i <= n;++ i)
            c[i - 2] = tmp[i];
        c[n - 1] = tmp[1] ^ tmp[2];
        dfs(n - 1);
        op.pop_back();
        op.push_back(2);
        for (int i = 1;i <= n - 2;++ i)
            c[i + 1] = tmp[i];
        c[1] = tmp[n] ^ tmp[n - 1];
        dfs(n - 1);
        op.pop_back();
    }
    void main()
    {
        fl = 0;
        for (int i = 1;i <= n;++ i)
            c[i] = a[i];
        dfs(n);
        if (fl)
        {
            puts("Yes");
            for (int x : ans)
                printf("%d ", x);
            printf("\n");
        }
        else
            puts("No");
    }
}

void solve()
{
    scanf("%d%d", &n, &m);
    for (int i = 1;i <= n;++ i)
        scanf("%d", &a[i]);
    for (int i = 1;i <= m;++ i)
        scanf("%d", &b[i]);
    if (n <= 16)
        BF::main();
    else if (m == 1)
    {
        for (int i = 1;i <= n;++ i)
            b[1] ^= a[i];
        if (!b[1])
            puts("No");
        else
        {
            puts("Yes");
            for (int i = 1;i <= n - m;++ i)
                printf("1");
            printf("\n");
        }
    }
}

int main()
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int T;
    scanf("%d%d", &tid, &T);
    while (T --)
        solve();

    return 0;
}