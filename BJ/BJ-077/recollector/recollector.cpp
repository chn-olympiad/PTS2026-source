#include<iostream>
#include<cstdio>
#include<algorithm>
#include<cassert>
#include<vector>
#include<set>
#include<bitset>
#include<ctime>
using namespace std;
typedef long long ll;
typedef pair<ll,ll> pll;
const ll mod=998244353;
inline ll read()
{
    ll x=0,f=1;
    char ch=getchar();
    while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
    while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
    return x*f;
}
inline char getc()
{
    char ch=getchar();
    while(ch!='0'&&ch!='1')ch=getchar();
    return ch;
}
ll power(ll a,ll b)
{
    ll r=1,w=a;
    while(b)
    {
        if(b&1)r=r*w%mod;
        w=w*w%mod,b>>=1;
    }
    return r;
}
ll n;
vector<ll> g[5005];
ll dp[5005][5005];
ll tmp[5005],mxd[5005],tt[5005],siz[5005],f[5005];
ll iv[5005],rx[5005];
ll sta[25][5005],tp,szf[25];
vector<ll> ve[20005];
void add(ll rt,ll l,ll r,ll ql,ll qr,ll v)
{
    if(ql>qr)return;
    if(ql<=l&&r<=qr){ve[rt].push_back(v);return;}
    ll mid=(l+r)>>1;
    if(ql<=mid)add(rt<<1,l,mid,ql,qr,v);
    if(mid+1<=qr)add(rt<<1|1,mid+1,r,ql,qr,v);
    return;
}
ll nrt;
void solv(ll rt,ll l,ll r)
{
    // cerr<<"qwq "<<nrt<<' '<<rt<<' '<<l<<' '<<r<<'\n';
    for(auto x:ve[rt])
    {
        for(int i=0;i<=szf[tp];i++)
        {
            for(int j=0;j<=mxd[x];j++)
            {
                sta[tp+1][i+j]+=sta[tp][i]*dp[x][j];sta[tp+1][i+j]%=mod;
            }
        }
        tp++,szf[tp]=szf[tp-1]+mxd[x];
    }
    if(l!=r)
    {
        ll mid=(l+r)>>1;
        solv(rt<<1,l,mid),solv(rt<<1|1,mid+1,r);
    }
    else
    {
        ll u=nrt,v=rx[l];
        for(int i=0;i<=szf[tp];i++)
        {
            for(int j=0;j<=mxd[v];j++)
            {
                ll x=sta[tp][i]*dp[v][j]%mod*iv[i+j]%mod*j;
                dp[u][j+1]+=x;
                dp[u][j+1]%=mod;
                f[v]+=x;
                f[v]%=mod;
            }
        }
    }
    for(auto x:ve[rt])
    {
        for(int i=0;i<=szf[tp];i++)sta[tp][i]=0;
        szf[tp]=0,tp--;
    }
}
void dfs(ll u,ll fa)
{
    for(auto v:g[u])
    {
        if(v==fa)continue;
        dfs(v,u);
        mxd[u]=max(mxd[u],mxd[v]),siz[u]+=siz[v];
    }
    mxd[u]++,siz[u]++;
    ll sz=g[u].size();
    if(u!=1)sz--;
    nrt=u;
    ll cn=0;
    for(auto v:g[u])
    {
        if(v==fa)continue;
        cn++;rx[cn]=v;
        add(1,1,sz,1,cn-1,v);
        add(1,1,sz,cn+1,sz,v);
    }
    tp=0,szf[0]=1,sta[0][0]=1;
    if(sz)solv(1,1,sz);
    // cerr<<"qwq "<<u<<' '<<sz<<'\n';
    for(int i=1;i<=4*sz;i++)ve[i].clear();
    if(u!=1&&g[u].size()==1)dp[u][1]=1;
}
void solve()
{
    n=read();
    for(int i=1;i<=n;i++)iv[i]=power(i,mod-2);
    for(int i=1;i<n;i++)
    {
        ll u=read(),v=read();
        g[u].push_back(v),g[v].push_back(u);
    }
    dfs(1,0);
    for(int i=2;i<=n;i++)f[i]=((1-f[i])%mod+mod)%mod;
    ll rs=0;
    for(int i=2;i<=n;i++)rs+=f[i]*siz[i],rs%=mod;
    cout<<rs<<'\n';
    for(int i=1;i<=n;i++)g[i].clear(),f[i]=mxd[i]=siz[i]=0;
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)dp[i][j]=0;
    return;
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    clock_t start=clock();
    ll c=read(),t=read();
    while(t--)solve();
    clock_t end=clock();
    // cerr<<(end-start)*1.00/CLOCKS_PER_SEC<<'\n';
    return c-c;
}