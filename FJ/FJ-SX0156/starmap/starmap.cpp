#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
int a[505][505],c[505],maxx;
vector<int> b;
bool vis[505];
void init(int c, int t){return;}
int f(int k)
{
    int tot = 0;
    for(int i = 1;i <= k;i++)
    {
        for(int j = i+1;j <= k;j++)
        {
            if(!a[c[i]][c[j]]) tot++;
            else tot--;
        }
    }
    return tot;
}
void dfs(int now,int k,int n)
{
    if(now > k)
    {
        if(f(k) > maxx)
        {
            maxx = f(k);
            b.clear();
            for(int i = 1;i <= k;i++) b.push_back(c[i]);
        }
        return;
    }
    for(int i = c[now-1]+1;i <= n;i++)
    {
        c[now] = i;
        dfs(now+1,k,n);
    }
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
    int sum = n*(n-1)/2,tot = k*(k-1)/2;
    int ans = (sum-m)/tot*tot+m;
    report(ans);
    for(int i = 0;i < m;i++) a[u[i]][v[i]] = a[v[i]][u[i]] = 1;
    while(true)
    {
        c[0] = 0;
        dfs(1,k,n);
        invert(b);
        for(int i = 1;i <= k;i++)
        {
            for(int j = i+1;j <= k;j++)
            {
                if(!a[b[i]][b[j]])
                {
                    a[b[i]][b[j]] = 1;
                    m++;
                }
                else
                {
                    a[b[i]][b[j]] = 0;
                    m--;
                }
            }
        }
        if(m == ans) break;
    }
    return;
}
