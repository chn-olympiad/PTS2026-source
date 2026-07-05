#include "starmap.h"
#include<iostream>
#include<vector>
using namespace std;
typedef int ll;
void init(int c,int t){}
ll du[505];
ll e[505][505];
vector<vector<int> >ans;
vector<int> tmp;
ll n,m,k;
void op(vector<int> &s)
{
    for(int i=0;i<k;i++)
    {
        for(int j=i+1;j<k;j++)
        {
            du[s[i]]-=e[s[i]][s[j]],du[s[j]]-=e[s[i]][s[j]];
            e[s[i]][s[j]]^=1,e[s[j]][s[i]]^=1;
            du[s[i]]+=e[s[i]][s[j]],du[s[j]]+=e[s[i]][s[j]];
        }
    }
}
void solvk3()
{
    while(1)
    {
        ll u=0;
        for(int i=1;i<=n;i++)if(du[i]>=2)u=i;
        if(!u)break;
        ll x=0,y=0;
        for(int i=1;i<=n;i++)
        {
            if(!e[u][i])continue;
            if(!x)x=i;
            else if(!y)y=i;
        }
        tmp.clear();
        tmp.push_back(u),tmp.push_back(x),tmp.push_back(y);
        op(tmp),ans.push_back(tmp);
    }
    ll sz=ans.size();
    for(int i=0;i<sz;i++)invert(ans[i]);
    ans.clear();
}
void starmap(int N,int M,int K,int p,vector<int> U,vector<int> V)
{
    // cerr<<"qwq\n";
    n=N,m=M,k=K;
    for(int i=1;i<=n;i++)du[i]=n-1;
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)e[i][j]=(i!=j);
    for(int i=0;i<m;i++)e[U[i]][V[i]]=e[V[i]][U[i]]=0,du[U[i]]--,du[V[i]]--;
    ll res=0;
    for(int i=1;i<=n;i++)
    {
        if(k%2&&du[i]%2)res++;
    }
    res/=2;
    res=n*(n-1)/2-res;
    ll cp=k*(k-1)/2;
    if(cp%2==0&&res%2!=(m)%2)
    {
        if(res!=n*(n-1)/2||k%2==0)res--;
        else res-=3;
    }
    report(res);
    if(k==3)solvk3();
    return;
}