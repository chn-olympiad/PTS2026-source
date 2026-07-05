#include <bits/stdc++.h>
#define ll long long
#define pll pair<ll,ll>
#define fs first
#define sc second
#define all(v) v.begin(),v.end()
#define pb push_back
#define ppb pop_back
using namespace std;
void MAX(ll &x,ll y){x=x>y?x:y;}
void MIN(ll &x,ll y){x=x<y?x:y;}
const ll N=5e3+5,MOD=998244353;
ll mod(ll x){return x%MOD;}
void ADD(ll &x,ll y){x=mod(x+y);}
void MUL(ll &x,ll y){x=mod(x*mod(y));}
ll qpow(ll x,ll k)
{
    ll ret=1;
    while(k)
    {
        if(k&1) ret=mod(ret*x);
        x=mod(x*x),k>>=1;
    }
    return ret;
}
ll inv[N];
ll n,g[N],sz[N],p1[N],s1[N],szp[N],szs[N],len[N],f[N][N],pre[N][N],suf[N][N];
vector<ll> e[N];
void add(ll x,ll y){e[x].pb(y);}
void get(ll *F,ll *G,ll y,ll sz)
{
    for(ll i=0;i<=sz+len[y];i++)
        F[i]=0;
    for(ll i=0;i<=sz;i++)
        for(ll j=1;j<=len[y];j++)
            ADD(F[i+j],G[i]*f[y][j]);
}
void dfs(ll x,ll F)
{
    len[x]=sz[x]=1,g[x]=0;
    for(ll y:e[x])
    {
        if(y==F) continue;
        dfs(y,x),sz[x]+=sz[y];
        MAX(len[x],len[y]+1);
    }
    for(ll i=0;i<=len[x];i++)
        f[x][i]=0;
    if(len[x]==1)
        return void(f[x][1]=1);
    reverse(all(e[x]));
    ll s=0,lst=0;
    for(ll y:e[x]) if(y^F)
        s1[y]=lst,szs[y]=s,get(suf[y],suf[lst],y,s),s+=len[y],lst=y;
    reverse(all(e[x])),s=0,lst=0;
    for(ll y:e[x]) if(y^F)
        p1[y]=lst,szp[y]=s,get(pre[y],pre[lst],y,s),s+=len[y],lst=y;
    for(auto y:e[x])
    {
        if(y==F) continue;
        for(ll i=0;i<=s-len[y];i++)
        {
            ll sum=0;
            for(ll j=max(i-szs[y],0ll);j<=min(i,szp[y]);j++)
                ADD(sum,pre[p1[y]][j]*suf[s1[y]][i-j]);
            if(!sum) continue;
            for(ll j=1;j<=len[y];j++)
            {
                if(!f[y][j]) continue;
                ll t=mod(mod(j*inv[i+j])*mod(sum*f[y][j]));
                ADD(g[y],t),ADD(f[x][j+1],t);
            }
        }
    }
}
void solve()
{
    cin>>n;
    for(ll i=1;i<=n;i++)
        e[i].clear();
    for(ll i=1,x,y;i<n;i++)
        cin>>x>>y,add(x,y),add(y,x);
    dfs(1,0);
    ll ans=0;
    for(ll i=2;i<=n;i++)
        ADD(ans,(1-g[i])*sz[i]);
    cout<<mod(ans+MOD)<<'\n';
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    inv[0]=inv[1]=1;
    for(ll i=2;i<=N-5;i++)
        inv[i]=MOD-mod(MOD/i*inv[MOD%i]);
    pre[0][0]=suf[0][0]=1;
    ll C,T;cin>>C>>T;
    while(T--) solve();
    return 0;
}