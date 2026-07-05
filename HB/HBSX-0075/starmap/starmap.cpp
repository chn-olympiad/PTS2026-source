#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
typedef long long ll;
const int N=505;
int id,T,a[N][N];
void init(int idd,int TT)
{
    id=idd;T=TT;
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v)
{
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++)a[i][j]=0;
    for(int i=0;i<m;i++)
    {
        a[u[i]][v[i]]=1;
        a[v[i]][u[i]]=1;
    }
    if(k==2)
    {
        report(n*(n-1)/2);
        for(int i=1;i<=n;i++)
            for(int j=1;j<i;j++)
                if(!a[i][j])
                {
                    vector<int>c;
                    c.push_back(i);c.push_back(j);
                    invert(c);
                }
        return;
    }
    report(n*(n-1)/2-2);
}