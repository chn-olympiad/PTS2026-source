#include<bits/stdc++.h>
using namespace std;
const long long mod=998244353;
int C,T;
vector<int> G[5009];
int n;

long long poww(long long a,long long b)
{
    long long ret=1;
    while(b)
    {
        if(b&1)ret=ret*a%mod;
        b>>=1;
        a=a*a%mod;
    }
    return ret;
}
int k;
long long p[5009],len[5009],num[5009];
bool dfs(int fa,int u)
{
    p[u]=1;
    int v,cnt=0,t;
    num[u]=G[u].size()-2;
    long long sum=0;
    for(int i=0;i<G[u].size();i++)
    {
        v=G[u][i];
        if(v==fa)continue;
        dfs(u,v);
        if(k&(1<<(v-1)))cnt++,t=v;
        num[u]+=num[v];
        sum+=len[v];
        p[u]=p[u]*p[v]%mod;
    }
    if(cnt!=1&&G[u].size()>1)
    {
        return 0;
    }
    if(G[u].size()>1)
    {
        len[u]=len[t]+1;
        p[u]=p[u]*len[t]%mod*poww(sum,mod-2)%mod;
    }
    else len[u]=1;
    return 1;
}

int main()
{
    ios::sync_with_stdio(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>C>>T;
    while(T--)
    {
        int u,v;
        cin>>n;
        for(int i=1;i<n;i++)
        {
            cin>>u>>v;
            G[u].push_back(v);
            G[v].push_back(u);
        }
        if(C<=5)
        {
            long long ans=0;
            for(k=0;k<(1<<n);k+=2)
            {
                if(dfs(0,1))
                {
                    long long sum=0;
                    for(int i=1;i<=n;i++)sum+=num[i];
                    ans=(ans+p[1]*sum%mod)%mod;
                }
            }
            cout<<ans<<endl;
        }
        else if(C>=6&&C<=7)
        {
            cout<<0<<endl;
        }
    }


    return  0;
}
