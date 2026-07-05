#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N=5e2+10;
int C,T;
void init(int c, int t)
{
    C=c,T=t;
    return;
}
struct syz
{
    int a,b,c,d;
}a[N*N];
int tp=0,kk;
int e[N][N];
void starmap(int n,int m,int k,int p, std::vector<int> u,std::vector<int> v)
{
    kk=k;
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++)
            e[i][j]=0;
    for(int i=0;i<m;i++)
    {
        e[u[i]][v[i]]=e[v[i]][u[i]]=1;
    }
    int cc=k*(k-1)/2;
    cc=cc&1;
    if(k&1)
    {
        for(int i=1;i<=k;i++)
        {
            for(int j=i+1;j<=k;j++)
            {
                e[i][j]^=1;
                e[j][i]^=1;
            }
        }
        for(int i=1;i<=n-2;i++)
        {
            for(int j=1;j<=n-2;j++)
            {
                if(i==j)continue;
                if(!e[i][j])
                {
                    e[i][j]^=1;
                    e[j][i]^=1;
                    e[i][n]^=1;
                    e[n][i]^=1;
                    e[j][n-1]^=1;
                    e[n-1][j]^=1;
                    e[n-1][n]^=1;
                    e[n][n-1]^=1;
                }
            }
        }
        for(int i=1;i<=n-2;i++)
            for(int j=1;j<=n-2;j++)
            {
                if(i==j)continue;
                if(e[i][n]+e[j][n-1]+e[i][n-1]+e[j][n]==4)
                {
                    e[i][n]^=1;
                    e[n][i]^=1;
                    e[j][n-1]^=1;
                    e[n-1][j]^=1;
                    e[i][n-1]^=1;
                    e[n-1][i]^=1;
                    e[j][n]^=1;
                    e[n][j]^=1;
                }
            }
        int cnt1=0,cnt2=0;
        for(int i=1;i<=n-2;i++)
            cnt1+=!e[i][n];
        for(int i=1;i<=n-2;i++)
            cnt2+=!e[i][n-1];
        for(int i=1;i<=n-2;i++)
            for(int j=1;j<=n-2;j++)
            {
                if(i==j)continue;
                if(!e[i][n]&&!e[j][n-1]&&!e[j][n]&&e[i][n-1]&&cnt1>=cnt2)
                {
                    e[i][n]^=1;
                    e[n][i]^=1;
                    e[j][n-1]^=1;
                    e[n-1][j]^=1;
                    e[i][n-1]^=1;
                    e[n-1][i]^=1;
                    e[j][n]^=1;
                    e[n][j]^=1;
                    cnt1--;
                    cnt2++;
                }
                if(!e[i][n-1]&&!e[j][n]&&!e[j][n-1]&&e[i][n]&&cnt1<=cnt2)
                {
                    e[i][n]^=1;
                    e[n][i]^=1;
                    e[j][n-1]^=1;
                    e[n-1][j]^=1;
                    e[i][n-1]^=1;
                    e[n-1][i]^=1;
                    e[j][n]^=1;
                    e[n][j]^=1;
                    cnt1++,cnt2--;
                }
            }
        for(int i=1;i<=n-2;i++)
            for(int j=1;j<=n-2;j++)
            {
                if(i==j)continue;
                if(e[i][n]+e[j][n-1]+e[i][n-1]+e[j][n]==0)
                {
                    e[i][n]^=1;
                    e[n][i]^=1;
                    e[j][n-1]^=1;
                    e[n-1][j]^=1;
                    e[i][n-1]^=1;
                    e[n-1][i]^=1;
                    e[j][n]^=1;
                    e[n][j]^=1;
                }
            }
        for(int i=1;i<=n-2;i++)
        {
            for(int j=1;j<=n-2;j++)
            {
                if(i==j)continue;
                if(!e[i][n]&&!e[j][n-1])
                {
                    e[i][j]^=1;
                    e[j][i]^=1;
                    e[i][n]^=1;
                    e[n][i]^=1;
                    e[j][n-1]^=1;
                    e[n-1][j]^=1;
                    e[n-1][n]^=1;
                    e[n][n-1]^=1;
                }
            }
        }
        int ans1=0,ans2=0;
        for(int i=1;i<=n;i++)
        {
            for(int j=i+1;j<=n;j++)
            {
                ans1+=e[i][j];
            }
        }
        ans1+=(abs(cnt1-cnt2))/4*2;
        for(int i=1;i<=n;i++)
            for(int j=1;j<=n;j++)
                e[i][j]=0;
        for(int i=0;i<m;i++)
        {
            e[u[i]][v[i]]=e[v[i]][u[i]]=1;
        }
        for(int i=1;i<=n-2;i++)
        {
            for(int j=1;j<=n-2;j++)
            {
                if(i==j)continue;
                if(!e[i][j])
                {
                    e[i][j]^=1;
                    e[j][i]^=1;
                    e[i][n]^=1;
                    e[n][i]^=1;
                    e[j][n-1]^=1;
                    e[n-1][j]^=1;
                    e[n-1][n]^=1;
                    e[n][n-1]^=1;
                }
            }
        }
        for(int i=1;i<=n-2;i++)
            for(int j=1;j<=n-2;j++)
            {
                if(i==j)continue;
                if(e[i][n]+e[j][n-1]+e[i][n-1]+e[j][n]==4)
                {
                    e[i][n]^=1;
                    e[n][i]^=1;
                    e[j][n-1]^=1;
                    e[n-1][j]^=1;
                    e[i][n-1]^=1;
                    e[n-1][i]^=1;
                    e[j][n]^=1;
                    e[n][j]^=1;
                }
            }
        cnt1=0,cnt2=0;
        for(int i=1;i<=n-2;i++)
            cnt1+=!e[i][n];
        for(int i=1;i<=n-2;i++)
            cnt2+=!e[i][n-1];
        for(int i=1;i<=n-2;i++)
            for(int j=1;j<=n-2;j++)
            {
                if(i==j)continue;
                if(!e[i][n]&&!e[j][n-1]&&!e[j][n]&&e[i][n-1]&&cnt1>=cnt2)
                {
                    e[i][n]^=1;
                    e[n][i]^=1;
                    e[j][n-1]^=1;
                    e[n-1][j]^=1;
                    e[i][n-1]^=1;
                    e[n-1][i]^=1;
                    e[j][n]^=1;
                    e[n][j]^=1;
                    cnt1--;
                    cnt2++;
                }
                if(!e[i][n-1]&&!e[j][n]&&!e[j][n-1]&&e[i][n]&&cnt1<=cnt2)
                {
                    e[i][n]^=1;
                    e[n][i]^=1;
                    e[j][n-1]^=1;
                    e[n-1][j]^=1;
                    e[i][n-1]^=1;
                    e[n-1][i]^=1;
                    e[j][n]^=1;
                    e[n][j]^=1;
                    cnt1++,cnt2--;
                }
            }
        for(int i=1;i<=n-2;i++)
            for(int j=1;j<=n-2;j++)
            {
                if(i==j)continue;
                if(e[i][n]+e[j][n-1]+e[i][n-1]+e[j][n]==0)
                {
                    e[i][n]^=1;
                    e[n][i]^=1;
                    e[j][n-1]^=1;
                    e[n-1][j]^=1;
                    e[i][n-1]^=1;
                    e[n-1][i]^=1;
                    e[j][n]^=1;
                    e[n][j]^=1;
                }
            }
        for(int i=1;i<=n-2;i++)
        {
            for(int j=1;j<=n-2;j++)
            {
                if(i==j)continue;
                if(!e[i][n]&&!e[j][n-1])
                {
                    e[i][j]^=1;
                    e[j][i]^=1;
                    e[i][n]^=1;
                    e[n][i]^=1;
                    e[j][n-1]^=1;
                    e[n-1][j]^=1;
                    e[n-1][n]^=1;
                    e[n][n-1]^=1;
                }
            }
        }
        for(int i=1;i<=n;i++)
        {
            for(int j=i+1;j<=n;j++)
            {
                ans2+=e[i][j];
            }
        }
        ans2+=(abs(cnt1-cnt2))/4*2;
        report(max(ans1,ans2));
    }
    else
    {
        if(cc||!((n*(n-1)/2-m)&1))report(n*(n-1)/2);
        else report(n*(n-1)/2-1);
    }
}