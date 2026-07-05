#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

const int M=105;
int C,T,N;
void init(int c,int t)
{
    C=c;T=t;
    return;
}
int t[M][M],a[M];
bool vis[M];
bool ok=0;
int ask(int l,int r)
{
    vector<int> s(N);
    for(int i=l;i<=r;i++)s[a[i]]=1;
    for(int i=0;i<N;i++)if(!s[i])return i;
    return N;
}
void dfs(int x)
{
    if(x>=N-1)
    {
        bool tmp=1;
        for(int i=0;i<N;i++)
        {
            for(int j=i;j<N;j++)
            {
                if(ask(i,j)!=t[i][j])
                {
                    tmp=0;
                    break;
                }
            }
            if(!tmp)break;
        }
        if(tmp)ok=1;
        return;
    }
    for(int i=0;i<N;i++)
    {
        if(vis[i])continue;
        vis[i]=1;
        a[x]=i;
        dfs(x+1);
        if(ok)return;
        vis[i]=0;
    }
}
vector<int> perm(int n)
{
    N=n;
    for(int i=0;i<N;i++)
    {
        for(int j=i;j<N;j++)
        {
            t[i][j]=query(i,j);
        }
    }
    a[0]=t[1][N-1];
    a[N-1]=t[0][N-2];
    vis[a[0]]=vis[a[N-1]]=1;
    ok=0;
    dfs(1);
    vector<int> b(N);
    for(int i=0;i<N;i++)b[i]=a[i];
    return b;
}