#include<bits/stdc++.h>
using namespace std;
long long n,t,x,y,ls[5005],ans[5005],ans1;
vector<long long> a[5005];
struct node
{
    long long sqb,szb;
}b[5005];
bool vis[5005];
long long qw(long long a,long long b)
{
    long long ans=a/b;
    a=a%b;
    while(a)
    {
        a=a+998244353;
        ans=ans+a/b;
        a=a%b;
    }
    return ans;
}
long long dfszs(long long wz)
{
    if(a[wz].size()==1)
    {
        ls[wz]=1;
        return 1;
    }
    vis[wz]=1;
    for(long long i=0;i<a[wz].size();i++)
    {
        if(vis[a[wz][i]]==0)
        {
            ls[wz]=ls[wz]+dfszs(a[wz][i]);
        }
    }
    return ls[wz];
}
void dfs(long long wz)
{
    if(a[wz].size()==1)
    {
        return;
    }
    vis[wz]=1;
    for(long long i=0;i<a[wz].size();i++)
    {
        if(vis[a[wz][i]]==0)
        {
            dfs(a[wz][i]);
            b[a[wz][i]].sqb=qw(ls[wz]-ls[a[wz][i]],ls[wz]);
            b[a[wz][i]].szb=qw(ls[a[wz][i]],ls[wz]);
        }
    }
    return;
}
void dfsans(long long wz,long long bj,long long cz)
{
    ans[wz]=(ans[wz]+cz*bj)%998244353;
    if(a[wz].size()==1)
    {
        return;
    }
    vis[wz]=1;
    for(long long i=0;i<a[wz].size();i++)
    {
        if(vis[a[wz][i]]==0)
        {
            dfsans(a[wz][i],bj,cz*b[a[wz][i]].szb);
            if((a[wz].size()>2&&wz!=1)||(a[wz].size()>1&&wz==1))
            {
                dfsans(a[wz][i],bj+1,cz*b[a[wz][i]].sqb);
            }
        }
    }
    return;
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>n>>t;
    while(t--)
    {
        ans1=0;
        memset(ans,0,sizeof(ans));
        memset(vis,0,sizeof(vis));
        memset(ls,0,sizeof(ls));
        memset(b,0,sizeof(b));
        cin>>n;
        for(long long i=1;i<n;i++)
        {
            cin>>x>>y;
            a[x].push_back(y);
            a[y].push_back(x);
        }
        ls[1]=dfszs(1);
        memset(vis,0,sizeof(vis));
        dfs(1);
        memset(vis,0,sizeof(vis));
        dfsans(1,0,1);
        for(long long i=2;i<=n;i++)
        {
            ans1=(ans1+ans[i])%998244353;
            a[i].clear();
        }
        cout<<ans1<<endl;
    }
    return 0;
}
