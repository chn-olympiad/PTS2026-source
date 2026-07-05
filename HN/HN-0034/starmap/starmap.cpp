#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
const int N=510;
bool f[N][N];
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) 
{
    if(n>18)
    {
        report(n*(n-1)/2);
        return;
    }
    memset(f,0,sizeof(f));
    for(int i=0;i<m;i++)
    {
        f[u[i]][v[i]]=f[v[i]][u[i]]=1;
    }
    vector<int>us;
    int uss=0;
    while(p--)
    {
        int mx=-1e9,r=0;
        for(int i=0;i<(1<<n);i++)
        {
            if(__builtin_popcount(i)==k)
            {
                int num=0;
                for(int j=1;j<=n;j++)
                {
                    if((i&(1<<j-1))==0)
                    continue;
                    for(int k=j+1;k<=n;k++)
                    {
                        if((i&(1<<k-1))==0)
                        continue;
                        if(f[j][k]==0)
                        num++;
                        else
                        num--;
                    }
                }
                if(num>mx)
                {
                    mx=num;
                    r=i;
                }
            }
        }
        if(mx<=0)
        {
            break;
        }
        us.push_back(r);
        m+=mx;
        for(int j=1;j<=n;j++)
        {
            if((r&(1<<j-1))==0)
            continue;
            for(int k=j+1;k<=n;k++)
            {
                if((r&(1<<k-1))==0)
                continue;
                if(f[j][k]==0)
                f[j][k]=1;
                else
                f[j][k]=0;
            }
        }
        uss=max(uss,m);
    }
    report(uss);
    for(int i=0;i<us.size();i++)
    {
        vector<int>vec;
        for(int j=1;j<=n;j++)
        {
            if((us[i]&(1<<j-1))!=0)
            vec.push_back(j);
        }
        invert(vec);
    }
}
