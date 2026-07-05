#include <bits/stdc++.h>
using namespace std;

// qwq
using ll=long long;
const int mod=998244353;
const int N=5005;
ll inv[N*N];
void init()
{
    for(int i=1;i<N*N;i++)
    {
        inv[i]=i==1?1:(mod-mod/i)*inv[mod%i]%mod;
    }
}
ll Pow(ll x,ll y)
{
    x%=mod;
    ll res=1;
    while(y)
    {
        if(y&1)res=res*x%mod;
        x=x*x%mod;
        y>>=1;
    }
    return res;
}
vector<int> G[N],H[N];
ll siz[N];
ll n,mx=0;
void dfs1(int u,int fa)
{
    siz[u]=1;
    for(auto v:G[u])
    {
        if(v==fa)continue;
        H[u].push_back(v);
        dfs1(v,u);
        siz[u]+=siz[v];
    }
    mx=max(mx,ll(H[u].size()));
}
ll a[N][N],p[N];
ll ans=0;
void dfs2(int u)
{
    for(auto v:H[u])dfs2(v);
    if(H[u].size()==0)
    {
        a[u][0]=1;
    }
    else if(H[u].size()==1)
    {
        int v=H[u][0];
        for(int i=0;i<=n;i++)a[u][i+1]=a[v][i];
        p[v]=1;
    }
    else if(H[u].size()==2)
    {
        int v=H[u][0],w=H[u][1];
        for(int i=0;i<=n;i++)
        {
            for(int j=0;j<=n;j++)
            {
                ll ii=i+1,jj=j+1;
                ll base=a[v][i]*a[w][j]%mod*inv[ii+jj]%mod;

                ll tmp1=base*(ii)%mod;
                a[u][ii]=(a[u][ii]+tmp1)%mod;
                p[v]=(p[v]+tmp1)%mod;

                ll tmp2=base*(jj)%mod;
                a[u][jj]=(a[u][jj]+tmp2)%mod;
                p[w]=(p[w]+tmp2)%mod;
            }
        }
        // cout<<">> "<<u<<' '<<v<<' '<<w<<'\n';
        // cout<<p[v]<<' '<<p[w]<<'\n';
    }
    else if(H[u].size()==3)
    {
        int v=H[u][0],w=H[u][1],z=H[u][2];
        for(int i=0;i<=n;i++)
        {
            for(int j=0;j<=n;j++)
            {
                for(int k=0;k<=n;k++)
                {
                    ll ii=i+1,jj=j+1,kk=k+1;
                    ll base=a[v][i]*a[w][j]%mod*a[z][k]%mod*inv[ii+jj+kk]%mod;

                    ll tmp1=base*(ii)%mod;
                    a[u][ii]=(a[u][ii]+tmp1)%mod;
                    p[v]=(p[v]+tmp1)%mod;

                    ll tmp2=base*(jj)%mod;
                    a[u][jj]=(a[u][jj]+tmp2)%mod;
                    p[w]=(p[w]+tmp2)%mod;

                    ll tmp3=base*(kk)%mod;
                    a[u][kk]=(a[u][kk]+tmp3)%mod;
                    p[z]=(p[z]+tmp3)%mod;
                }
            }
        }
        // cout<<">> "<<u<<' '<<v<<' '<<w<<'\n';
        // cout<<p[v]<<' '<<p[w]<<'\n';
    }
    else if(H[u].size()==4)
    {
        int v=H[u][0],w=H[u][1],z=H[u][2],e=H[u][3];
        for(int i=0;i<=n;i++)
        {
            for(int j=0;j<=n;j++)
            {
                for(int k=0;k<=n;k++)
                {
                    for(int l=0;l<=n;l++)
                    {
                        ll ii=i+1,jj=j+1,kk=k+1,uu=l+1;
                        ll base=a[v][i]*a[w][j]%mod*a[z][k]%mod*a[e][l]%mod*inv[ii+jj+kk+uu]%mod;

                        ll tmp1=base*(ii)%mod;
                        a[u][ii]=(a[u][ii]+tmp1)%mod;
                        p[v]=(p[v]+tmp1)%mod;

                        ll tmp2=base*(jj)%mod;
                        a[u][jj]=(a[u][jj]+tmp2)%mod;
                        p[w]=(p[w]+tmp2)%mod;

                        ll tmp3=base*(kk)%mod;
                        a[u][kk]=(a[u][kk]+tmp3)%mod;
                        p[z]=(p[z]+tmp3)%mod;

                        ll tmp4=base*(uu)%mod;
                        a[u][uu]=(a[u][uu]+tmp4)%mod;
                        p[e]=(p[e]+tmp4)%mod;
                    }
                }
            }
        }
        // cout<<">> "<<u<<' '<<v<<' '<<w<<'\n';
        // cout<<p[v]<<' '<<p[w]<<'\n';
    }
    for(auto v:H[u])ans=(ans+(mod+1-p[v])*siz[v]%mod)%mod;
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    init();
    int c,T;
    cin>>c>>T;
    while(T--)
    {
        cin>>n;
        for(int i=0;i<=n;i++)
        {
            G[i].clear();
            H[i].clear();
            for(int j=0;j<=n;j++)a[i][j]=0;
            p[i]=ans=mx=0;
        }
        for(int i=1;i<n;i++)
        {
            int u,v;
            cin>>u>>v;
            G[u].push_back(v);
            G[v].push_back(u);
        }
        dfs1(1,0);
        dfs2(1);
        cout<<ans<<'\n';
    }
    return 0;
}