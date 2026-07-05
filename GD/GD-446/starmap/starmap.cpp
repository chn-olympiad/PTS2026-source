#include<bits/stdc++.h>
#include "starmap.h"
void init(int c,int t)
{
    return;
}
const int zxr_maxn=505;
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v)
{
    long long s[zxr_maxn],s0=0,s1=0;
    for(int i=1;i<=n;i++)s[i]=0;
    for(int i=0;i<m;i++)
    {
        s[u[i]]++;
        s[v[i]]++;
    }
    for(int i=1;i<=n;i++)
    {
        if(s[i]&1)s1++;
        else s0++;
    }
    if(k&1)
    {
        if(n&1)report(n*(n-1)/2-s1/2);
        else report(n*(n-1)/2-s0/2);
    }
    else
    {
        report(n*(n-1)/2);
    }
}