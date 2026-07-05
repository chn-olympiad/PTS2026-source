#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;

const int _=505;

int N,M,K,P;
int G[_][_];
int tot,cnt;
vector<int> op,ans[_*_];

void init(int c,int t){}
bool flag;
void dfs(int x,int lst)
{
    if(flag) return;
    if(x==K)
    {
        int cnt=0;
        for(int i=0;i<K;i++)
        {
            for(int j=i+1;j<K;j++)
            {
                if(G[op[i]][op[j]]) cnt--;
                else cnt++;
            }
        }
        if(cnt>0)
        {
            flag=1;
        }
        return;
    }
    for(int i=lst+1;i<=N;i++)
    {
        op[x]=i;
        dfs(x+1,i);
        if(flag) return;
    }
}

void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
    tot=0;
    for(int i=1;i<=n;i++)
    {
        for(int j=i+1;j<=n;j++) G[i][j]=0;
    }
    N=n,M=m,K=k,P=p;
    op.resize(k);
    for(int i=0;i<m;i++)
    {
        G[u[i]][v[i]]=1;
    }
    while(1)
    {
        flag=0;
        dfs(0,0);
        if(flag)
        {
            ans[++tot]=op;
            for(int i=0;i<k;i++)
            {
                for(int j=i+1;j<k;j++)
                {
                    G[op[i]][op[j]]^=1;
                }
            }
        }
        else break;
    }
    cnt=0;
    for(int i=1;i<=n;i++)
    {
        for(int j=i+1;j<=n;j++) cnt+=G[i][j];
    }
    report(cnt);
    for(int i=1;i<=tot;i++) invert(ans[i]);
}
