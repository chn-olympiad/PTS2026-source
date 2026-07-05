#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
int d[600];
void init(int c,int t)
{
    return;
}

void starmap(int n,int m,int k,int p,std::vector<int>u,std::vector<int>v)
{
    for(int i=1;i<=n;i++)d[i]=0;
    for(int i=0;i<m;i++)d[u[i]]++,d[v[i]]++;
    int ans=0;
    for(int i=1;i<=n;i++)ans+=((n-1-d[i])/((k&1)+1)*((k&1)+1)+d[i]);
    ans/=2;
    int fl=3;
    if((k%4==0||k%4==1)&&((ans&1)!=(m&1)))
        {
            for(int i=1;i<=n;i++)
                if((d[i]&1)!=(k&1))fl=1;
            ans-=fl;
        }
    report(ans);
}
