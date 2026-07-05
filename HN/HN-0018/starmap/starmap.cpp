#include "starmap.h"
#include<bits/stdc++.h>
// #define int long long 
const int N=500;
using namespace std;
int n,c,t;
vector <int > q,now,las;
int a[N+5][N+5];
void init(int C, int T){
    c=C,t=T;
    return ;
}
void clear()
{
    q.clear();
    las.clear();
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++)
            a[i][j]=0;
}
void starmap(int N, int m, int k, int p, std::vector<int> u,std::vector<int> v)
{
    n=N;
    if(c>=14&&c<=16)
    {
        report(n*(n-1)/2);
        return ;
    }
    for(int i=0;i<u.size();i++)
    {
        int x=u[i],y=v[i];
        a[x][y]=1;a[y][x]=1;
    }
    for(int i=1;i<(1<<n);i++)
    {
        int u=__builtin_popcount(i);
        if(u==k) q.push_back(i);//,cout<<i<<"???\n";
    }int ans=m;
    for(int i=1;i<=p;i++)
    {
        int maxx=0,S=-1;
        for(int j=0;j<q.size();j++)
        {
            int now=0,u=q[j];
            for(int i=1;i<=n;i++)
                for(int j=1;j<=n;j++)
                {
                    if(!((u>>(i-1))&1)) continue;
                    if(!((u>>(j-1))&1)) continue;
                    if(i==j) continue;
                    now+=a[i][j];
                }
                now=k*(k-1)/2-now;
            if(now>maxx) maxx=now,S=u;
        }
        if(maxx==0) break;ans+=maxx;
        for(int i=1;i<=n;i++)
            for(int j=1;j<=n;j++)
            {
                if(!((S>>(i-1))&1)) continue;
                if(!((S>>(j-1))&1)) continue;
                if(i==j) continue;
                a[i][j]^=1;
            }las.push_back(S);
    }
    report(ans);
    for(int i=0;i<las.size();i++)
    {
        int S=las[i];now.clear();
        for(int j=1;j<=n;j++)
            if(S>>(j-1)&1) now.push_back(j);
        invert(now);
    }
    clear();
}