#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
#define ld long double 
#define ll int 
const ld esp=1e-12,base=0.998;
const int N_=505;
ll edge[N_][N_],M,N,K,E[N_][N_],c[N_],a[N_],ans,P,tt,sum,tot;
vector <ll> Q[5*N_+N_*N_];
ld T;
void init(int c, int t) {
    tt=t;
    return;
}
ll ask()
{
    ll res=0;
    for(int i=1;i<=N;i++)
        for(int j=i+1;j<=N;j++)res+=E[i][j];
    return res;
}
void clear()
{
    memset(edge,0,sizeof(0));
    ans=0;
    for(int i=1;i<=tot;i++)Q[i].clear();
}
void work()//fire
{
    ll o=clock();
    tot=0;sum=0;
    T=2000;
    while(T>esp)
    {
        for(int i=1;i<=300;i++)
        {
            ll l=rand()%N+1,r=rand()%N+1;
            swap(c[l],c[r]);
        }
        for(int i=1;i<=K;i++)a[i]=c[i];
        for(int i=1;i<=K;i++)
            for(int j=i+1;j<=K;j++)E[a[i]][a[j]]=edge[a[i]][a[j]],E[a[j]][a[i]]=edge[a[j]][a[i]];
        for(int i=1;i<=K;i++)
            for(int j=i+1;j<=K;j++)E[a[i]][a[j]]^=1,E[a[j]][a[i]]^=1;
        ll dis=ask()-ans;
        if(dis>0)
        {
            ans+=dis;
            for(int i=1;i<=K;i++)
                for(int j=i+1;j<=K;j++)edge[a[i]][a[j]]=E[a[i]][a[j]],edge[a[j]][a[i]]=E[a[j]][a[i]];
            ++tot;
            for(int i=1;i<=K;i++)Q[tot].push_back(a[i]);
            sum=tot;
        }
        else 
        {
            if(exp(-dis/T)*RAND_MAX>2*rand())
            {
                for(int i=1;i<=K;i++)
                    for(int j=i+1;j<=K;j++)edge[a[i]][a[j]]=E[a[i]][a[j]],edge[a[j]][a[i]]=E[a[j]][a[i]];
                ++tot;
                for(int i=1;i<=K;i++)Q[tot].push_back(a[i]);
            }
        }
        T*=base;
    }
}// the most is edge
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) 
{
    clear();
    N=n,M=m,P=p,K=k;
    for(int i=0;i<M;i++)edge[u[i]][v[i]]=edge[v[i]][u[i]]=1,E[u[i]][v[i]]=1,E[v[i]][u[i]]=1,ans++;
    for(int i=1;i<=n;i++)c[i]=i;
    for(int i=1;i<=20000;i++)
    {
        ll l=rand()%N+1,r=rand()%N+1;
        swap(c[l],c[r]);
    }
    work();
    report(ans);
    for(int i=1;i<=min(sum,P);i++)invert(Q[i]);
}
