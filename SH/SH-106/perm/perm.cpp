#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

const int N1 = 10 + 5;

bool flag, vis[N1], vis2[N1];
vector <int> ans;
int C, n, pos0, pos1, a[N1], mp[N1][N1];

void init(int c, int t) 
{
    C = c;
    return;
}

void clear1()
{
    pos0 = pos1 = 0;
    for (int i = 0; i < n; i++)
    {
        a[i] = 0;
        vis[i] = 0;
    }
    for (int l = 0; l < n; l++)
        for (int r = l; r < n; r++)
            mp[l][r] = 0;
    ans.clear();
    flag = false;
}

bool check()
{
    for (int l = 0; l <= pos0; l++)
        for (int r = pos0; r < n; r++)
        {
            for (int i = 0; i < n; i++)
                vis2[i] = false;
            for (int i = l; i <= r; i++)
                vis2[a[i]] = true;
            for (int i = 0; i < n; i++)
                if (!vis2[i])
                {
                    if (i != mp[l][r])  return false;
                    break;
                }
        }
}

void dfs (int step)
{
    if (flag)   return;
    if (step > n)
    {
        if (check())   
        {
            flag = true;
            for (int i = 0; i < n; i++)
            {
                if (a[i] == -1) ans.push_back(0);
                else    ans.push_back(a[i]);
            }
            return;
        } 
    }
    if (a[step])
    {
        dfs (step + 1);
        return;
    }
    for (int i = 2; i < n; i++)
    {
        if (vis[i]) continue;
        vis[i] = true;
        a[step] = i;
        dfs (step + 1);
        vis[i] = false;
        a[step] = 0;
    }
}

vector <int> solve1()
{
    clear1();
    for (int l = 0; l < n; l++)
        for (int r = l; r < n; r++)
            mp[l][r] = query (l, r);
    for (int i = 0; i < n; i++)
        if (mp[i][i] == 1)  
        {
            pos0 = i;
            a[i] = -1;
            break;
        }
    for (int i = pos0; i >= 0; i--)
        if (mp[i][pos0] > 1)
        {
            pos1 = i;
            a[i] = 1;
            break;
        }
    for (int i = pos0; i < n; i++)
        if (mp[pos0][i] > 1)
        {
            pos1 = i;
            a[i] = 1;
            break;
        }
    dfs(1);
    return ans;
}

vector <int> perm (int nn) 
{
    n = nn;
    if (C <= 3) return solve1();
    return ans;
}