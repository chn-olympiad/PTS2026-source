#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N = 3e4 + 5;
vector <int> an;
int mx[15][15],mx2[N];
int vis[N],tvis[N];
int id,tn,fnd;
void init(int c,int t)
{
    id = c;
    return ;
}
bool check()
{
    for(int i = 0;i<tn;i++)
    {
        for(int j = 0;j<tn;j++)  tvis[j] = 0;
        int ls = 0;
        for(int j = i;j<tn;j++)
        {
            if(an[j] == ls)
            {
                ls++;
                while(tvis[ls])  ls++;
            }
            tvis[an[j]] = 1;
            if(ls != mx[i][j])  return 0;
        }
    }
    return 1;
}
void dfs(int u)
{
    if(u == tn+1)
    {
        if(!check())  return ;
        fnd = 1;
        return ;
    }
    for(int i = 0;i<tn;i++)
    {
        if(vis[i])  continue;
        vis[i] = 1;
        an[u-1] = i;
        dfs(u+1);
        vis[i] = 0;
        if(fnd) return ;
    }
}
vector <int> perm(int n)
{
    an.clear();
    for(int i = 0;i<n;i++)
    {
        an.push_back(-1);
        vis[i] = 0;
    }
    if(id <= 3)
    {
        tn = n;
        for(int i = 0;i<n;i++)  for(int j = i;j<n;j++)  mx[i][j] = query(i,j);
        dfs(1);
    }
    else
    {
        mx2[0] = 1;
        for(int i = 1;i<n;i++)
        {
            mx2[i] = query(0,i);
            if(mx2[i] != mx2[i-1])
            {
                an[i] = mx2[i-1];
                vis[mx2[i-1]] = 1;
            }
        }
        for(int i = 0,j = 0;i<n && j<n;i++)
        {
            while(vis[j] && j<n)   j++;
            if(an[i] != -1) continue;
            an[i] = j;
            vis[j] = 1;
        }
    }
    // for(int v:an)   cout << v <<" ";
    return an;
}