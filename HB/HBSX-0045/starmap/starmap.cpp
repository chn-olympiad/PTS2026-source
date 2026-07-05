#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t)
{
    return;
}
bool e[1005][1005];

void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v)
{
    memset(e,0,sizeof(e));
    int U,V;
    for(int i=0;i<m;i++)
    {
        U=u[i],V=v[i];
        e[U][V]=1;
        e[V][U]=1;
    }
    if(k==2)
    {
        report(min(n*(n-1)/2,m+p));
        vector<int> ans;
        int cnt=0;
        for(int i=1;i<=n;i++)
        {
            for(int j=1;j<=n;j++)
            {
                if(i!=j && e[i][j]==0 && cnt<p)
                {
                    ans.clear(),ans.push_back(i),ans.push_back(j);
                    invert(ans);
                    cnt++;
                    e[i][j]=1;
                    e[j][i]=1;
                }
            }
        }
        return ;
    }
    report(n*(n-1)/2);
}
