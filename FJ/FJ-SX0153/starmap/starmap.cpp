#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
int tp;
void init(int c,int T)
{
    tp=c;
    return;
}
bool g[505][505];
int du[505];
void solve1(int n,int p)
{
    // cout << "djfkdsjf" << endl;
    int cnt=0;
    for(int i=1;i<=n;i++)
    {
        int now=0;
        for(int j=1;j<=n;j++) if(i!=j) if(!g[i][j])
        {
            // cout << i << ' ' << j << endl;
            if(now)
            {
                // cout << i << ' ' << j << ' ' << now << endl;
                vector<int> q;
                q.push_back(i);
                q.push_back(now);
                q.push_back(j);
                invert(q);
                cnt++;
                g[i][j]^=1,g[j][i]^=1;
                g[i][now]^=1,g[now][i]^=1;
                g[now][j]^=1,g[j][now]^=1;
                now=0;
            }
            else now=j;
        }
    }
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
    for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) g[i][j]=0;
    for(int i=0;i<m;i++)
    {
        g[u[i]][v[i]]=g[v[i]][u[i]]=1;
    }
    for(int i=1;i<=n;i++) du[i]=0;
    for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) if(g[i][j]) du[i]++;
    if(k%2==1)
    {
        // for(int i=1;i<=n;i++) cout << du[i] << ' ';
        // cout << endl;
        int ans=0;
        for(int i=1;i<=n;i++) ans+=(n-1-du[i])/2*2+du[i];
        ans/=2;
        if((k*(k-1)/2)%2==0)
        {
            if(ans%2!=m%2)
            {
                if(ans==n*(n-1)/2) ans-=3;
                else ans--;
            }
        }
        report(ans);
        if(tp>=5 && tp<=7) solve1(n,p);
        return;
    }
    if((k*(k-1)/2)%2==0)
    {
        int ans=(n*(n-1)/2-m)/2*2+m;
        report(ans);
        return;
    }
    report(n*(n-1)/2);
    return;
}