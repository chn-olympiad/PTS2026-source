#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=5005,mod=998244353;
int C,T,n;
ll l[N],P[N],Poly[N],tmp[N][N],ans[N],g[N][N],h[N],sz[N],f[N][N],inv[N];
vector<int>v[N];
ll qpow(ll a,ll b)
{
    ll ans=1,base=a;
    while(b)
    {
        if(b&1)ans*=base,ans%=mod;
        base*=base,base%=mod,b>>=1;
    }
    return ans;
}
void dfs(int p,int faa)
{
    sz[p]=1;
    g[p][0]=1;
    for(int t:v[p])
    {
        if(t==faa)continue;
        dfs(t,p);
        sz[p]+=sz[t];
        for(int j=sz[p];j>=1;j--)
            for(int k=1;k<=j;k++)
                g[p][j]=(g[p][j-k]*f[t][k]%mod+g[p][j])%mod;
    }
    if(v[p].size()==1)f[p][1]=1;
    if(v[p].size()==2&&p!=1||v[p].size()==1&&p==1)
    {
        int t;
        if(v[p][0]==faa)t=v[p][1];
        else t=v[p][0];
        P[t]=1;
        for(int i=1;i<=sz[p];i++)
            f[p][i]=(f[p][i]+f[t][i-1]*P[t]%mod)%mod;
        P[t]=(mod+1-P[t])%mod;
        return;
    }
    h[0]=1;
    for(int t:v[p])
    {
        if(t==faa)continue;
        for(int j=1;j<=sz[p];j++)
        {
            h[j]=g[p][j];
            for(int k=1;k<=min(1ll*j,sz[t]);k++)
                h[j]=(h[j]-h[j-k]*f[t][k]%mod+mod)%mod;
        }
        for(int i=1;i<=sz[t];i++)
            for(int j=1;j<=sz[p]-sz[t];j++)
                P[t]=(P[t]+f[t][i]*i%mod*inv[i+j]%mod*h[j]%mod)%mod;
        for(int i=1;i<=sz[p];i++)
            f[p][i]=(f[p][i]+f[t][i-1]*P[t]%mod)%mod;
        P[t]=(mod+1-P[t])%mod;
    }
}
void DFS(int p,int faa)
{
    if(p>1)
    {
        for(int i=0;i<=n;i++)tmp[p][i]=Poly[i];
        for(int i=n;i>=1;i--)
            Poly[i]=(Poly[i-1]*P[p]%mod+Poly[i]*(mod+1-P[p])%mod)%mod;
        Poly[0]=Poly[0]*(mod+1-P[p])%mod;
        for(int i=0;i<=n;i++)
            ans[p]=(ans[p]+i*Poly[i]%mod)%mod;
    }
    for(int t:v[p])
    {
        if(t==faa)continue;
        DFS(t,p);
    }
    for(int i=0;i<=n;i++)Poly[i]=tmp[p][i];
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>C>>T;
    for(int i=1;i<=5000;i++)inv[i]=qpow(i,mod-2);
    while(T--)
    {
        cin>>n;
        for(int i=1;i<=n-1;i++)
        {
            int a,b;
            cin>>a>>b;
            v[a].push_back(b);
            v[b].push_back(a);
        }
        dfs(1,0);
        Poly[0]=1;
        DFS(1,0);
        ll res=0;
        for(int i=1;i<=n;i++)
            res=(res+ans[i])%mod;
        cout<<res<<'\n';
        for(int i=1;i<=n;i++)
        {
            v[i].clear(),Poly[i]=l[i]=P[i]=ans[i]=h[i]=sz[i]=0;
            for(int j=0;j<=n;j++)f[i][j]=g[i][j]=0;
        }
    }
    return 0;
}
/*
0 1
6
1 2
1 3
2 4
2 5
4 6


0 1
3
1 2
2 3
*/
