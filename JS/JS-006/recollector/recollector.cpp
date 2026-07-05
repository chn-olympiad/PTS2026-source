#include <bits/stdc++.h>
#define rep(i,n) for(int i=0,del##i##verme=int(n);i<del##i##verme;++i)
#define rep1(i,n) for(int i=1,parano##i##a=int(n);i<=parano##i##a;++i)
#define per(i,n) for(int i=int(n)-1;i>=0;--i)
#define per1(i,n) for(int i=int(n);i>=1;--i)
#define pb push_back
#define mp make_pair
#define fi first
#define se second
#define y0 LingLuo
#define y1 VividCycle
typedef long long ll;
typedef unsigned long long ull;
typedef long double ldb;
const ll mod1=998244353;
using namespace std;
int ctest,t,n;
vector<int> con[5005];
int siz[5005],mxl[5005];
ll f[5005][5005];
ll iv[5005];
ll qkpw(ll a,ll b)
{
    ll r=1;
    while(b)
    {
        if(b&1) r=r*a%mod1;
        a=a*a%mod1;
        b>>=1;
    }
    return r;
}
void init()
{
    rep1(i,5000) iv[i]=qkpw(i,mod1-2);
}
ll dp[9005],nw[9005],qwq[9005];// on sum l
int lt,lt2;
ll ans;
void add(int len,ll *v)
{
    int l2=lt+len;
    memset(nw,0,sizeof(ll)*(l2+2));
    rep(j,len+1) if(v[j]) rep(i,lt+1)
    {
        nw[i+j]=(nw[i+j]+dp[i]*v[j])%mod1;
    }
    lt=l2;
    memcpy(dp,nw,sizeof(ll)*(lt+2));
}
void del(int len,ll *v)
{
    int c=0;while(!v[c]) ++c;
    memset(nw,0,sizeof(ll)*(lt+2));
    ll d=qkpw(v[c],mod1-2);
    int l2=lt-len;
    rep(i,l2+1)
    {
        nw[i]=dp[i+c]*d%mod1;
        rep(j,len+1)
        {
            dp[i+j]=(dp[i+j]+(mod1-nw[i])*v[j])%mod1;
        }
    }
    memcpy(dp,nw,sizeof(ll)*(lt+2));
    lt=l2;
}
ll calc(int len,ll *v,int ver)
{
    ll res=0;
    rep(j,len+1) if(v[j]) rep(i,lt+1)
    {
        ll prb=dp[i]*v[j]%mod1*iv[i+j]%mod1*j%mod1;
        res+=prb;
        f[ver][j+1]+=prb;
    }
    res=mod1+1-(res%mod1);
    return res%=mod1;
}
void solve(int ver,int par)
{
    int heavy=0;
    memset(f[ver],0,sizeof(ll)*(n+3));
    siz[ver]=1;mxl[ver]=1;
    for(int x:con[ver]) if(x!=par)
    {
        solve(x,ver);siz[ver]+=siz[x];
        if(mxl[x]+1>mxl[ver])
        {
            mxl[ver]=mxl[x]+1;
            heavy=x;
        }
    }
    if(heavy==0)
    {
        f[ver][1]=1;return ;
    }
    memcpy(dp,f[heavy],sizeof(ll)*(n+2));
    lt=mxl[heavy];
    for(int x:con[ver]) if(x!=par&&x!=heavy) add(mxl[x],f[x]);
  //  cout<<"total len = "<<lt<<" for ver = "<<ver<<endl;
  //  rep(i,lt+1) cout<<dp[i]<<" \n"[i==lt];
    lt2=lt;
    memcpy(qwq,dp,sizeof(ll)*(lt+2));
    for(int x:con[ver]) if(x!=par&&x!=heavy)
    {
        del(mxl[x],f[x]);
        ll val=calc(mxl[x],f[x],ver);
        ans=(ans+val*siz[x])%mod1;
        lt=lt2;
        memcpy(dp,qwq,sizeof(ll)*(lt2+2));
    }
    memset(dp,0,sizeof(ll)*(n+2));
    dp[0]=1;lt=0;
    for(int x:con[ver]) if(x!=par&&x!=heavy) add(mxl[x],f[x]);
    ll val=calc(mxl[heavy],f[heavy],ver);
    ans=(ans+val*siz[heavy])%mod1;
    rep(i,mxl[ver]+1) f[ver][i]%=mod1;
  //  cout<<ver<<" max dep = "<<mxl[ver]<<"\n";
  //  rep1(i,mxl[ver]) cout<<f[ver][i]<<" \n"[i==mxl[ver]];
}
void Q()
{
    cin>>n;
    rep1(i,n) con[i].clear();
    rep1(i,n-1)
    {
        int u,v;
        cin>>u>>v;con[u].pb(v);con[v].pb(u);
    }
    ans=0;
    solve(1,0);
    cout<<ans<<'\n';
}
int main()
{
    #ifndef DEBUG
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    #endif
    ios_base::sync_with_stdio(false);cin.tie(0);
    init();
    cin>>ctest>>t;
    while(t--)Q();
    return 0;
}
// miandui xiongxiande jinhou bie likai wo