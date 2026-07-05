#include <bits/stdc++.h>

using namespace std;

const int N = 210, lim = 15, M = 2000;

int n, k;
string s, t, ans;

bool OK;

bool check(int m)
{
    bool A = false;
    int cnt = 0;

    for(int len = 0; len < m; len++)
    {
        for(int l = 0, r = len; r < m; l++, r++)
        {
            if(t.substr(l, len + 1) < s)
            {
                cnt++;
            }
            A |= (t.substr(l, len + 1) == s);
        }
    }

    // if(A == true)
    // {
    //     fprintf(stderr, "%d\n", cnt);
    // }
    return A == true && cnt == k;
}

int len;

void dfs(int step)
{
    if(step >= n)
    {
        if(check(step))
        {
            OK = true;
            ans = t;
            len = step;
        }
    }

    if(OK || step == lim)
    {
        return;
    }

    t[step] = '0';
    dfs(step + 1);
    t[step] = '1';
    dfs(step + 1);
}

void SpecialA()
{
    t.clear();
    for(int i = 1; i <= lim; i++)
    {
        t.push_back(0);
    }

    OK = false;
    len = 0;

    dfs(0);

    if(OK == true)
    {
        printf("%s\n", ans.substr(0, len).c_str());
        return;
    }
    
    printf("Impossible\n");
}

bitset<60> dp[M + 10][2010][2];

void calc(int i, int j, int o, int l)
{
    if(i == 0)
    {
        return;
    }

    for(int prel = 0; prel <= 50; prel++)
    {
        if(l == 0)
        {
            if(dp[i - 1][j][o][prel])
            {
                t.push_back('1');
                calc(i - 1, j, o, prel);
                return;
            }
        }
        else
        {
            if(o == 1 && prel + 1 >= n && dp[i - 1][j - l][0][prel])
            {
                t.push_back('0');
                calc(i - 1, j - l, 0, prel);
                return;
            }
            if(dp[i - 1][j - l][o][prel])
            {
                t.push_back('0');
                calc(i - 1, j - l, o, prel);
                return;
            }
        }
    }
}

void SpecialB()
{
    t.clear();
    for(int i = 0; i <= M; i++)
    {
        for(int j = 0; j <= 2000; j++)
        {
            dp[i][j][0].reset();
            dp[i][j][1].reset();
        }
    }

    dp[0][0][0][0] = true;
    for(int i = 0; i < M; i++)
    for(int j = 0; j < 2000; j++)
    for(int o = 0; o <= 1; o++)
    for(int l = 0; l < 50; l++)
    {
        if(dp[i][j][o][l] == false)
        {
            continue;
        }

        // if(dp[i][k][0][l] == true)
        // {
        //     printf("Impossible\n");
        //     return;
        // }

        if(i >= n && dp[i][k][1][l] == true)
        {
            calc(i, k, 1, l);
            reverse(t.begin(), t.end());
            printf("%s\n", t.c_str());
            return;
        }

        int x = min(l + 1, n - 1);
        if(j + x <= M)
        {
            dp[i + 1][j + x][o || (l + 1 >= n)][x] = true; // 0
        }
        dp[i + 1][j][o][0] = true; // 1
    }

    printf("Impossible\n");
}

char S[N];

int main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);

    int c, T;
    scanf("%d %d", &c, &T);

    while(T--)
    {
        scanf("%d %d %s", &n, &k, S);

        s = S;

        if(c <= 3)
        {
            SpecialA();
        }
        else if(c <= 6)
        {
            SpecialB();
        }
    }

    return 0;
}