#include "starmap.h"
#include<iostream>
#include<vector>
using namespace std;
int c,t;
void init(int cc,int tt)
{
    c=cc,t=tt;
}
int n,m,k,p;
const int nr=510;
int g[nr][nr],gg[nr][nr];
int cnt3[nr][nr][nr];
int num[nr*nr],cur;
bool ok;
int b[nr];
void dfs(int x,int cnt)
{
    if(cnt>k)return;
    if(cnt+n+1-x<k)return;
    if(x==n+1)
    {
        int delta=0;
        for(int i=1;i<=k;i++)
            for(int j=i+1;j<=k;j++)
                if(g[b[i]][b[j]]==0)delta++;
                else delta--;
        if(delta>0)ok=1;
        return;
    }
    dfs(x+1,cnt);
    if(ok)return;
    b[cnt+1]=x;
    dfs(x+1,cnt+1);
}
void starmap(int nn,int mm,int kk,int pp,vector<int>uu,vector<int>vv)
{
    n=nn,m=mm,k=kk,p=pp;
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++)g[i][j]=0;
    for(int i=0;i<m;i++)
        g[uu[i]][vv[i]]=g[vv[i]][uu[i]]=1;
    if(c<=7)
    {
        for(int i=1;i<=n;i++)
            for(int j=1;j<=n;j++)gg[i][j]=g[i][j];
        for(int i=1;i<n;i++)
            for(int j=i+1;j<n;j++)
                if(!gg[i][j])
                {
                    gg[i][j]^=1;
                    gg[i][n]^=1;
                    gg[j][n]^=1;
                }
        int cnt=(n-1)*(n-2)/2,cnt0=0;
        for(int i=1;i<n;i++)
            if(gg[i][n])cnt++;
            else cnt0++;
        report(cnt+cnt0/2);
        for(int i=1;i<n;i++)
            for(int j=i+1;j<n;j++)
                if(!g[i][j])
                {
                    g[i][j]^=1;
                    g[i][n]^=1;
                    g[j][n]^=1;
                    vector<int>now;
                    now.push_back(i),now.push_back(j),now.push_back(n);
                    invert(now);
                }
        int lst=0;
        for(int i=1;i<n;i++)
            if(!g[i][n])
            {
                if(lst)
                {
                    vector<int>now;
                    now.push_back(lst),now.push_back(i),now.push_back(n);
                    invert(now);
                    lst=0;
                }
                else lst=i;
            }
    }
}
