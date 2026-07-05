#include<bits/stdc++.h>
using namespace std;

const int N = 4009;

int n, m, tid;

char s[N];

int ans[N];

namespace BF
{
    int t[N], tn;
    int Len, ans[N];
    void dfs(int n)
    {
        if (n >= Len)
            return;
        int f = 0;
        for (int i = 1;i <= n - tn + 1;++ i)
        {
            int fl = 1;
            for (int j = i;j <= i + tn - 1;++ j)
                fl &= (t[j] == s[j - i + 1]);
            if (fl)
            {
                f = 1;
                break;
            }
        }
        if (f)
        {
            string str;
            for (int i = 1;i <= tn;++ i)
                if (!s[i])
                    str += '0';
                else
                    str += '1';
            int sum = 0;
            for (int l = 1;l <= n;++ l)
            {
                string S;
                for (int r = l;r <= n;++ r)
                {
                    if (!t[r])
                        S += '0';
                    else
                        S += '1';
                    sum += (S < str);
                }
            }
            if (sum == m && n < Len)
            {
                Len = n;
                for (int i = 1;i <= n;++ i)
                    ans[i] = t[i];
            }
        }
        for (int i : {0, 1})
            t[n + 1] = i, dfs(n + 1);
    }
    void main()
    {
        tn = n;
        Len = 16;
        dfs(0);
        if (Len < 16)
        {
            for (int i = 1;i <= Len;++ i)
                printf("%d", ans[i]);
            printf("\n");
        }
        else
            puts("Impossible");
    }
}

namespace taskB
{
    bool f[2009][59][2009];
    void main()
    {
        int sum = n - 1;
        for (int i = 1;i < n;++ i)
            sum += i;
        if (sum > m)
        {
            puts("Impossible");
            return;
        }
        m -= sum;
        for (int i = n, j = 0;j < n;++ j)
            for (int k = 0;k <= m;++ k)
                f[i][j][k] = 0;
        f[n][n - 1][m] = 1;
        if (!m)
        {
            for (int i = 1;i <= n;++ i)
                printf("0");
            return;
        }
        for (int i = n + 1;i <= 2000;++ i)
        {
            for (int j = 0;j < n;++ j)
                for (int k = 0;k <= m;++ k)
                    f[i][j][k] = 0;       
            for (int j = 0;j < n;++ j)
                for (int k = 0;k <= m;++ k)
                    if (f[i - 1][j][k])
                    {
                        if (min(n - 1, j + 1) <= k)
                            f[i][min(n - 1, j + 1)][k - min(n - 1, j + 1)] = 1;
                        f[i][0][k] = 1;
                    }
            for (int j = 0;j < n;++ j)
                if (f[i][j][0])
                {
                    int ci = i, cj = j, ck = 0;
                    for (int i = 1;i <= n;++ i)
                        ans[i] = 0;
                    while (ci > n)
                    {
                        ck += cj;
                        if (cj == n - 1 && f[ci - 1][cj][ck])
                        {
                            ans[ci] = 0;
                        }
                        else if (cj && f[ci - 1][cj - 1][ck])
                        {
                            ans[ci] = 0;
                            -- cj;
                        }
                        else if (!cj)
                        {
                            ans[ci] = 1;
                            for (int t = 0;t <= n;++ t)
                                if (f[ci - 1][t][ck])
                                    cj = t;
                        }
                        -- ci;
                    }
                    for (int j = 1;j <= i;++ j)
                        printf("%d", ans[j]);
                    printf("\n");
                    return;
                }
        }
        puts("Impossible");
    }
}

namespace CCC
{
    const int M = 209 * 209;
    int tr[M][2], cnt, En, L[209], fail[M];
    int ty[M], val[M];
    void ins(int l, int r)
    {
        int u = 0;
        for (int i = r;i >= l;-- i)
        {
            int c = s[i];
            if (!tr[u][c])
                tr[u][c] = ++ cnt;
            u = tr[u][c];
            int len = min(r - i + 1, L[i]);
            if (len < n)
            {
                if (s[len + 1])
                    ty[u] = 1;
                else
                    ty[u] = 0, val[u] = len;
            }
            else
                val[u] = len - 1, ty[u] = 0;
        }
        if (l == 1 && r == n)
            En = u;
    }
    vector < bitset < 2009 > > f[2][4059];
    void init(int i)
    {
        for (int t : {0, 1})
            f[t][i] = vector < bitset < 2009 > > (cnt + 1);
    }
    void bd()
    {
        queue < int > q;
        for (int i : {0, 1})
            if (tr[0][i])
                q.push(tr[0][i]);
        while (!q.empty())
        {
            int u = q.front();
            q.pop();
            for (int i = 0;i < 2;++ i)
                if (!tr[u][i])
                    tr[u][i] = tr[fail[u]][i];
                else
                    fail[tr[u][i]] = tr[fail[u]][i], q.push(tr[u][i]);
        }
    }
    void main()
    {
        for (int i = 0;i <= cnt;++ i)
        {
            fail[i] = val[i] = ty[i] = 0;
            for (int j = 0;j < 2;++ j)
                tr[i][j] = 0;
        }
        cnt = 0;
        for (int i = 1;i <= n;++ i)
        {
            L[i] = 0;
            while (L[i] < n - i + 1 && s[L[i] + 1] == s[i + L[i]])
                ++ L[i];
        }
        for (int l = 1;l <= n;++ l)
            ins(1, l);
        for (int t : {0, 1})
            for (int i = 0;i < 4059;++ i)
                f[t][i] = vector < bitset < 2009 > > ();
        if (s[1])
            ty[0] = 1;
        bd();
        init(0);
        f[0][0][0][m] = 1;
        for (int i = 1;i <= 4000;++ i)
        {
            init(i);
            for (int t : {0, 1})
                for (int u = 0;u <= cnt;++ u)
                    for (int c : {0, 1})
                    {
                        int v = tr[u][c], j = ty[v] ? i : val[v];
                        f[t][i][v] |= (f[t][i - 1][u] >> j);
                    }
            f[1][i][En] |= f[0][i][En];
            for (int j = 0;j <= cnt;++ j)
                if (f[1][i][j][0])
                {
                    int top = 0;
                    int t = 1, ci = i, cv = j, ck = 0;
                    while (ci)
                    {
                        ck += ty[cv] ? ci : val[cv];
                        if (t && cv == En)
                            t = 0;
                        for (int u = 0;u <= cnt;++ u)
                            if (f[t][ci - 1][u][ck] && (tr[u][0] == cv || tr[u][1] == cv))
                            {
                                if (tr[u][0] == cv)
                                    ans[++ top] = 0;
                                else
                                    ans[++ top] = 1;
                                -- ci, cv = u;
                                break;
                            }
                    }
                    for (int i = 1;i <= top;++ i)
                        printf("%d", ans[i]);
                    printf("\n");
                    return;
                }
        }
        puts("Impossible");
    }
}

void solve()
{
    scanf("%d%d", &n, &m);
    scanf("%s", s + 1);
    for (int i = 1;i <= n;++ i)
        s[i] -= '0';
    if (n == 1 && s[1] == '0')
    {
        if (m)
            puts("Impossible");
        else
            printf("%d\n", s[1]);
        return;
    }
    if (tid <= 3)
        BF::main();
    else if (tid > 3 && tid <= 6)
        taskB::main();
    else if (n <= 50)
        CCC::main();
}

int main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int T;
    scanf("%d%d", &tid, &T);
    while (T --)
        solve();

    return 0;
}