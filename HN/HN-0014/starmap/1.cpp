#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
int id[20][20];
int pop(int x){return __builtin_popcount(x);}
vector<pair<int,int> > e;
int c[30];
bool insert(int x)
{
    for(int i=28;i>=0;i--)
        if(x>>i&1)
        {
            if(!c[i]){c[i]=x;return 1;}
            x^=c[i];
        }
    return 0;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) 
{
    int cnt=0;
    for(int i=1;i<=n;i++)
        for(int j=i+1;j<=n;j++)
            id[i][j]=id[j][i]=cnt++;
    e.clear();
    memset(c,0,sizeof(c));
    for(int s=0;s<(1<<n);s++)
    {
        if(pop(s)!=k) continue;
        int now=0;
        for(int i=1;i<=n;i++)
            for(int j=i+1;j<=n;j++)
                if((s>>(i-1)&1)&&(s>>(j-1)&1))
                    now|=1<<id[i][j];
        if(insert(now)) e.emplace_back(s,now);
    }
    int now=0;
    for(int i=0;i<m;i++) now|=1<<id[u[i]][v[i]];
    int ans1=0,ans2=0;
    for(int s=0;s<(1<<e.size());s++)
    {
        int v=now;
        for(int i=0;i<e.size();i++) if(s>>i&1) v^=e[i].second;
        if(pop(v)>ans1) 
        {
            ans1=pop(v),ans2=s;
            if(ans1==n*(n-1)/2) break;
        }
    }
    report(ans1);
    for(int i=0;i<e.size();i++)
    {
        if(ans2>>i&1^1) continue;
        vector<int> vt;
        int s=e[i].first;
        for(int j=0;j<n;j++) if(s>>j&1) vt.emplace_back(j+1);
        invert(vt);
    }
}
