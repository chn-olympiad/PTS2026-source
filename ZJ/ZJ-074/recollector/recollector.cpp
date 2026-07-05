#include<bits/stdc++.h>
#define ll long long
#define rg register
using namespace std;
namespace yl
{
    const ll mod=998244353;

    const int N=5e3;
    int n;
    vector<int>e[N+5];

    ll ny[N+5];
    inline ll qpow(ll x,ll p)
    {
        ll res=1;
        for(;p;p>>=1,(x*=x)%=mod)
            if(p&1) (res*=x)%=mod;
        return res;
    }

    int siz[N+5],lenf[N+5],leng[N+5],son[N+5];
    ll f[N+5][N+5],g[N+5][N+5],ans;

    inline bool cmp(const int& x,const int& y){return lenf[x]<lenf[y];}
    void dfs(const int u,const int fa)
    {
        siz[u]=1;
        while(lenf[u]) f[u][lenf[u]--]=0;
        for(rg int i=0;i<e[u].size();++i)
            if(e[u][i]^fa) dfs(e[u][i],u),siz[u]+=siz[e[u][i]];
        sort(e[u].begin(),e[u].end(),cmp);
        for(rg int i=0,v;i<e[u].size();++i)
        {
            if(e[u][i]==fa) continue;
            g[u][leng[u]=son[u]=0]=1;
            for(rg int j=0;j<e[u].size();++j)
            {
                if(j==i||(v=e[u][j])==fa) continue;
                for(rg int s=leng[u];;--s)
                {
                    for(rg int l=lenf[v];l;--l)
                        (g[u][s+l]+=g[u][s]*f[v][l]%mod)%=mod;
                    g[u][s]=0;if(s==son[u]) break;
                }++son[u],leng[u]+=lenf[v];
            }v=e[u][i];
            for(rg int j=1;j<=lenf[v];++j)
                for(rg int l=son[u];l<=leng[u];++l)
                    (ans+=f[v][j]*g[u][l]%mod*l%mod*ny[j+l]%mod*siz[v]%mod)%=mod,
                    (f[u][j+1]+=f[v][j]*g[u][l]%mod*j%mod*ny[j+l]%mod)%=mod;
            lenf[u]=max(lenf[u],lenf[v]+1);
            while(leng[u]) g[u][leng[u]--]=0;
        }if(!lenf[u]) f[u][lenf[u]=1]=1;
    }

    inline void solve(const int C)
    {
        cin>>n;
        for(rg int i=1;i<=n;++i) ny[i]=qpow(i,mod-2);
        for(rg int i=1,u,v;i<n;++i)
            cin>>u>>v,
            e[u].push_back(v),e[v].push_back(u);
        ans=0,dfs(1,0),cout<<ans%mod<<'\n';
        for(rg int i=1;i<=n;++i) e[i].clear();
    }
}

signed main()
{
    cin.tie(nullptr)->sync_with_stdio(false);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int C,T;cin>>C>>T;while(T--) yl::solve(C);
    return 0;
}