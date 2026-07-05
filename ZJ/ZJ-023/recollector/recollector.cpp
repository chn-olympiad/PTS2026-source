#include<bits/stdc++.h>
using namespace std;
const int N=5010,mod=998244353;
typedef long long ll;
int c,T;
int n;
vector<int> g[N];
ll ans;
ll dp[N][N];
int h[N],sz[N];
ll binpow(ll a,ll b)
{
    ll res=1;
    while(b)
    {
        if(b&1) (res*=a)%=mod;
        (a*=a)%=mod,b>>=1;
    }
    return res;
}
int lim;
ll f[N];
ll tmp[20][N];
int p,t,son[N];
ll inv[N];
void solve(int l,int r,int dep)
{
    // cerr<<l<<" "<<r<<" "<<dep<<endl;
    if(l==r)
    {
        int now=son[l];
        for(int i=1;i<=h[now];i++) for(int j=0;j<=lim;j++)
        {
            // if(p==2) printf("%d %lld\n",now,dp[now][i]);
            (dp[p][i+1]+=dp[now][i]*f[j]%mod*i%mod*inv[i+j])%=mod;
            (ans+=dp[now][i]*f[j]%mod*i%mod*inv[i+j]%mod*(sz[p]-sz[now]-1))%=mod;
        }
        return ;
    }
    int mid=(l+r)>>1,nowlim=lim;
    for(int i=0;i<=nowlim;i++) tmp[dep][i]=f[i];
    for(int s=mid+1;s<=r;lim+=h[son[s]],s++) for(int i=lim;i>=0;f[i]=0,i--) for(int j=1;j<=h[son[s]];j++) (f[i+j]+=f[i]*dp[son[s]][j])%=mod;
    solve(l,mid,dep+1);
    for(int i=0;i<=nowlim;i++) f[i]=tmp[dep][i];
    for(int i=nowlim+1;i<=lim;i++) f[i]=0;
    lim=nowlim;
    for(int s=l;s<=mid;lim+=h[son[s]],s++) for(int i=lim;i>=0;f[i]=0,i--) for(int j=1;j<=h[son[s]];j++) (f[i+j]+=f[i]*dp[son[s]][j])%=mod;
    solve(mid+1,r,dep+1);
    for(int i=0;i<=nowlim;i++) f[i]=tmp[dep][i];
    for(int i=nowlim+1;i<=lim;i++) f[i]=0;
    lim=nowlim;
    return ;
}
void dfs(int u,int fa)
{
    sz[u]=1;
    for(int v:g[u]) if(v!=fa) dfs(v,u),sz[u]+=sz[v];
    t=0;
    for(int v:g[u]) if(v!=fa) son[++t]=v,h[u]=max(h[u],h[v]);
    h[u]++;
    for(int i=1;i<=h[u];i++) dp[u][i]=0;
    if(t) lim=0,f[0]=1,p=u,solve(1,t,1);
    else dp[u][1]=1;
    // printf("u:%d\n",u);
    // for(int i=1;i<=h[u];i++) printf("%lld ",dp[u][i]);
    // printf("\n");
    return ;
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%d%d",&c,&T);
    while(T--)
    {
        scanf("%d",&n),ans=0;
        for(int i=1;i<=n;i++) g[i].clear(),h[i]=0,inv[i]=binpow(i,mod-2);
        for(int i=1;i<n;i++)
        {
            int u,v;
            scanf("%d%d",&u,&v);
            g[u].push_back(v),g[v].push_back(u);
        }
        dfs(1,0);
        printf("%lld\n",ans);
    }
}