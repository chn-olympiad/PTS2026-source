#include<bits/stdc++.h>
#define fi first
#define se second
#define pb push_back
#define fr(i,a,b) for(int i=a;i<=b;++i)
#define fd(i,a,b) for(int i=a;i>=b;--i)
using namespace std;
using ll=long long;
using ull=unsigned ll;
using ld=long double;
using pii=pair<int,int>;
template<typename T>
void ckmax(T &x,T y){x=x>y?x:y;}
template<typename T>
void ckmin(T &x,T y){x=x<y?x:y;}
constexpr int N=5000,MOD=998244353;
ll ksm(ll x,ll y=MOD-2)
{
    ll res=1;
    while(y)
    {
        if(y&1) res=res*x%MOD;
        x=x*x%MOD;
        y>>=1;
    }
    return res;
}
int C,T;
int n;
vector<int>E[N+5];
ll inv[N+5];
ll g[N+5];
ll f[N+5][N+5];
ll pre[N+5][N+5];
ll suf[N+5][N+5];
int pres[N+5];
int sufs[N+5];
int dep[N+5];
int siz[N+5];
void dfs(int x,int fa)
{
    dep[x]=siz[x]=1;
    for(int v:E[x])
    {
        if(v==fa) continue;
        dfs(v,x);
        ckmax(dep[x],dep[v]+1);
        siz[x]+=siz[v];
    }
    pre[0][0]=1;
    fr(i,1,E[x].size())
    {
        int v=E[x][i-1];
        pres[i]=pres[i-1];
        if(v==fa)
        {
            fr(j,0,pres[i]) pre[i][j]=pre[i-1][j];
            continue;
        }
        pres[i]+=dep[v];
        fr(j,0,pres[i]) pre[i][j]=0;
        fr(j,0,pres[i-1])
        {
            if(!pre[i-1][j]) continue;
            fr(k,1,dep[v]) (pre[i][j+k]+=pre[i-1][j]*f[v][k])%=MOD;
        }
    }
    suf[E[x].size()+1][0]=1;
    sufs[E[x].size()+1]=0;
    fd(i,E[x].size(),1)
    {
        int v=E[x][i-1];
        sufs[i]=sufs[i+1];
        if(v==fa)
        {
            fr(j,0,sufs[i]) suf[i][j]=suf[i+1][j];
            continue;
        }
        sufs[i]+=dep[v];
        fr(j,0,sufs[i]) suf[i][j]=0;
        fr(j,0,sufs[i+1])
        {
            if(!suf[i+1][j]) continue;
            fr(k,1,dep[v]) (suf[i][j+k]+=suf[i+1][j]*f[v][k])%=MOD;
        }
    }
    fr(i,1,dep[x]) f[x][i]=0;
    if(dep[x]==1) f[x][1]=1;
    g[x]=0;
    fr(i,1,E[x].size())
    {
        int v=E[x][i-1];
        if(v==fa) continue;
        fr(a,1,dep[v])
        {
            if(!f[v][a]) continue;
            fr(v1,0,pres[i-1])
            {
                if(!pre[i-1][v1]) continue;
                fr(v2,0,sufs[i+1])
                {
                    if(!suf[i+1][v2]) continue;
                    ll val=f[v][a]*a%MOD*inv[v1+a+v2]%MOD*pre[i-1][v1]%MOD*suf[i+1][v2];
                    (f[x][a+1]+=val)%=MOD;
                    (g[v]+=val)%=MOD;
                }
            }
        }
    }
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    fr(i,1,N) inv[i]=ksm(i);
    scanf("%d%d",&C,&T);
    while(T--)
    {
        scanf("%d",&n);
        fr(i,1,n) E[i].clear();
        fr(i,2,n)
        {
            int u,v;
            scanf("%d%d",&u,&v);
            E[u].pb(v);
            E[v].pb(u);
        }
        dfs(1,0);
        ll ans=0;
        fr(i,2,n) (ans+=siz[i]*(1-g[i]))%=MOD;
        ans=(ans+MOD)%MOD;
        printf("%lld\n",ans);
    }
    return 0;
}