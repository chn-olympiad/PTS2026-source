#include "perm.h"
#include <bits/stdc++.h>

using namespace std;

const int N1 = 15, N2 = 3e4 + 4;
int nn, m, ces, ttt;
int a[N1], used[N1], q[N1][N1], flag, _0;
int tmpa[N2], tt[N2];
vector<int> ans;

void check()
{
    int t[11];
    for (int i = 0; i <= nn - 1; i++)
    {
        for (int j = i + 1; j <= nn - 1; j++)
        {
            int minn = -1;
            for (int k = 0; k <= nn; k++) t[k] = 0;
            for (int k = i; k <= j; k++) t[a[k]] = 1;
            for (int k = 0; k <= nn; k++)
                if (t[k] == 0)
                {
                    minn = k;
                    break;
                }
            if (minn != q[i][j])
            {
                return ;
            }
        }
    }
    flag = 1;
    for (int i = 0; i <= nn - 1; i++)
        ans.push_back(a[i]);
    return ;
}

void dfs(int now)
{
    if (now == nn)
    {
        check();
        return ;
    }
    if (now == _0) dfs(now + 1);
    else 
    {
        for (int i = 1; i <= nn; i++)
        {
            if (!used[i] && !flag)
            {
                used[i] = 1;
                a[now] = i;
                dfs(now + 1);
                used[i] = 0;
            }
        }
    }
}

void init(int c, int t)
{
    ces = c;
    ttt = t;
}

vector<int> perm(int n)
{
    nn = n;
    if (ces <= 3)
    {
        flag = 0;
        ans.clear();
        memset(a, 0, sizeof(a));

        for (int i = 0; i <= nn - 1; i++)
            for (int j = i; j <= nn - 1; j++)
                q[i][j] = query(i, j);
        used[0] = 1;

        for (int i = 0; i <= nn - 1; i++)
        {
            if (q[i][i] == 1)
            {
                _0 = i;
                a[i] = 0;
                break;
            }
        }

        dfs(0);
    }
    else if (ces == 11 || ces == 12)
    {
        int l, r;
        ans.clear();
        for (int i = 0; i <= nn; i++) tmpa[i] = -1;

        for (int i = 0; i <= nn - 1; i++)
        {
            int q = query(i, i);
            if (q == 1)
            {
                l = i;
                r = i;
                m = i;
                tmpa[i] = 0;
                break;
            }
        }
        for (int i = 1; i <= nn - 1; i++)
        {
            if (l - 1 >= 0)
            {
                int q = query(l - 1, r);
                if (q != i)
                {
                    tmpa[l - 1] = i;
                    l--;
                }
                else 
                {
                    tmpa[r + 1] = i;
                    r++;
                }
            }
            else {break; }
        }
        for (int i = 0; i <= nn - 1; i++) tt[i] = 0;
        for (int i = 0; i <= nn - 1; i++)
        {
            if (tmpa[i] == -1) continue;
            tt[tmpa[i]] = 1;
        }
        int p = -1;
        for (int i = 0; i <= nn - 1; i++)
        {
            if (tt[i] == 0)
            {
                p = i;
                break;
            }
        }
        for (int i = r + 1; i <= nn - 1; i++)
        {
            tmpa[i] = p;
            for (; p <= nn - 1; p++)
            {
                if (tt[p] == 0) break;
            }
        }
        for (int i = 0; i <= nn - 1; i++)
            ans.push_back(tmpa[i]);
    }
    else {}

    return ans;
}