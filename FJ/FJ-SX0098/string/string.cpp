#include <bits/stdc++.h>

using namespace std;

const int N = 70;

int n, k, m, b[N], as[N], asl, ss[N], cnt, start;
char s[202];
string sb;

int check(int now)
{
    cnt = 0;
    for (int i = 1; i <= now; i++)
    {
        for (int j = i; j <= now; j++)
        {
            string sa;
            for (int kk = i; kk <= j; kk++)
                sa.push_back(b[kk] + '0');
            if (sa < sb) cnt++;
        }
    }
    return cnt;
}

void dfs2(int now, int kkkkkkkk)
{
    if (clock() - start >= 0.15 * CLOCKS_PER_SEC) return ;
    if (now > 2 * n + 3) return ;
    if (now > asl) return ;
    int c = check(now - 1);
    if (c == kkkkkkkk)
    {
        for (int i = 1; i <= now - 1; i++) as[i] = b[i];
        asl = now - 1;
        return ;
    }
    b[now] = 0;
    dfs2(now + 1, kkkkkkkk);
    b[now] = 1;
    dfs2(now + 1, kkkkkkkk);
}

void check1()
{
    for (int i = 1; i <= n; i++)
    {
        b[m + i] = ss[i];
    }
    dfs2(m + n + 1, k);
}

void dfs(int now)
{
    if (now > asl) return ;
    if (now == m + 1)
    {
        check1();
        return ;
    }
    b[now] = 1;
    dfs(now + 1);
    b[now] = 0;
    dfs(now + 1);
}

void solve()
{
    n = 0; k = 0; memset(s, 0, sizeof(s));
    sb.clear();

    scanf("%d%d", &n, &k);
    scanf("%s", s);
    int flag0 = 1, flag1 = 1;
    
    for (int i = 0; i < n; i++)
    {
        if (s[i] == '0') flag1 = 0;
        if (s[i] == '1') flag0 = 0;
        sb.push_back(s[i]);
    }

    if (n <= 15 && k <= 200)
    {
        for (int i = 1; i <= n; i++)
            ss[i] = s[i - 1] - '0';
        asl = 0x3f3f3f3f;
        for (int i = 0; i <= n; i++)
        {
            start = clock();
            m = i;
            memset(b, 0 ,sizeof(b));
            // printf("m:%d\n",m);
            dfs(i);
        }
        if (asl == 0x3f3f3f3f) printf("Impossible");
        else 
            for (int i = 1; i <= asl; i++)
            {
                cout << as[i];
            }
        puts("");
    }

    else if (flag0)
    {
        if (n * (n + 1) - 1 > k)
        {
            puts("Impossible");
            return ;
        }
        int ans = -1, tmp = k, res1 = 0, res2 = 0;
        for (int i = n; ; i++)
        {
            int a = i * (i + 1) / 2 - (i - n + 1) * (i - n + 2) / 2;
            if (a > tmp) break;
            res1 = a; res2 = i;
        }

        tmp -= res1;
        for (int i = 1; i <= res2; i++) putchar('0');
        if (tmp != 0) putchar('1');

        while (tmp > 0)
        {
            for (int i = 1; ; i++)
            {
                int a = i * (i + 1) / 2;
                if (i - n + 1 >= 1) a -= (i - n + 1) * (i - n + 2) / 2;
                if (a > tmp) break;
                res1 = a; res2 = i;
            }
            tmp -= res1;
            for (int i = 1; i <= res2; i++) cout << 0;
            if (tmp != 0) cout << 1;
        }
        puts("");
    }
    return ;
}

int main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int c, T;
    scanf("%d%d", &c, &T);
    while (T--)
    {
        solve();
    }

    return 0;
}
