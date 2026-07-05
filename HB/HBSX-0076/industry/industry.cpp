#include<bits/stdc++.h>
using namespace std;
long long n,m,s,t,r,x,y,c[2005],b[2005][2005],ans;
vector<long long> a[2005];
bool vis[2005],vis1[2005];
long long dfs1(long long wz)
{
    c[wz]=1;
    for(long long i=0;i<a[wz].size();i++)
    {
        if(vis1[a[wz][i]]==0)
        {
            vis1[wz]=1;
            c[wz]=c[wz]+dfs1(a[wz][i]);
        }
    }
    if(c[wz]==0)
    {
        c[wz]++;
    }
    return c[wz];
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>n;
    cin>>n;
    for(long long i=1;i<n;i++)
    {
        cin>>x>>y;
        a[x].push_back(y);
        a[y].push_back(x);
    }
    memset(b,0,sizeof(b));
    for(long long i=1;i<=n;i++)
    {
        for(long long j=1;j<=n;j++)
        {
            b[i][j]=1;
        }
    }
    for(long long i=1;i<=n;i++)
    {
        memset(vis1,0,sizeof(vis1));
        memset(c,0,sizeof(c));
        c[i]=dfs1(i);
        for(long long j=1;j<=n;j++)
        {
            for(long long k=j+1;k<=n;k++)
            {
                if(c[j]>c[k])
                {
                    b[i][k]++;
                }
                else if(c[j]<c[k])
                {
                    b[i][j]++;
                }
            }
        }
        memset(vis,0,sizeof(vis));
    }
    cin>>m;
    for(long long i=1;i<=m;i++)
    {
        cin>>s>>t>>x>>y>>r;
        ans=0;
        for(long long k=1;k<=n;k++)
        {
            for(long long j=1;j<=n;j++)
            {
                bool bj1,bj2;
                if(x==0)
                {
                    bj1=(k<s);
                }
                else
                {
                    bj1=(k<b[s][t]);
                }
                if(y==0)
                {
                    bj2=(j<t);
                }
                else
                {
                    bj2=(j<b[s][t]);
                }
                if(bj1&&bj2&&b[k][j]<=r)
                {
                    ans++;
                }
            }
        }
        cout<<ans<<endl;
    }
    return 0;
}
