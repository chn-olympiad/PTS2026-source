#include<bits/stdc++.h>
#define rep(i, a, b) for (int i=(a),i##__END__=(b);i<=i##__END__;++i)
#define drep(i, a, b) for (int i=(a),i##__END__=(b);i>=i##__END__;--i)
using namespace std;
using ll = long long;
constexpr ll mod=998244353;
constexpr int N=2e6+10;

ll qpow(ll x,ll y){
  if (y<0)y+=mod-1;
  if (x==mod-1)return y&1?x:1;
  ll z=1;
  for (;y;y>>=1){
    if (y&1)z=z*x%mod;
    x=x*x%mod;
  }
  return z;
}

ll fac[N],ifac[N];
void initcomb(int B=N-5){
  fac[0]=1;
  rep(i,1,B)fac[i]=fac[i-1]*i%mod;
  ifac[B]=qpow(fac[B],-1);
  drep(i,B,1)ifac[i-1]=ifac[i]*i%mod;
}
ll binom(int n,int m){
  if (n<m||m<0)return 0;
  return fac[n]*ifac[m]%mod*ifac[n-m]%mod;
}
ll dpow(int n,int m){
  if (n<m||m<0)return 0;
  return fac[n]*ifac[n-m]%mod;
}

void ofile(string s){
  freopen((s+".in").c_str(),"r",stdin);
  freopen((s+".out").c_str(),"w",stdout);
}

int caseid;

int n,sz[5010];
vector<int>G[5010];
ll dp[5010][5010],f[5010],g[5010],iv[200010],ans;

void DP(const vector<int>&sons,int ban1,int ban2){
  f[0]=g[0]=1;
  int now=0;
  for (auto v:sons)if (v!=ban1&&v!=ban2){
    rep(j,0,now+sz[v])g[j]=f[j],f[j]=0;
    rep(k,0,sz[v])if (dp[v][k])rep(j,0,now)
      (f[j+k]+=g[j]*dp[v][k])%=mod;
    now+=sz[v];
  }
}

void dfs(int u,int p){
  sz[u]=1;
  rep(i,0,n+1)dp[u][i]=0;
  for (auto v:G[u])if (v^p){
    dfs(v,u);
    sz[u]+=sz[v];
  }
  if (sz[u]==1){
    dp[u][1]=1;
    return ;
  }
  DP(G[u],p,p);
  f[sz[u]]=0;
  for (auto v:G[u])if (v^p){
    // cout<<u<<' '<<v<<":\n";
    // rep(j,0,sz[u])cout<<f[j]<<' ';
    // cout<<'\n';
    // rep(j,0,sz[v])cout<<dp[v][j]<<' ';
    // cout<<'\n';
    int fir=1;
    while (!dp[v][fir])++fir;
    // cout<<"!! "<<fir<<'\n';
    ll z=qpow(dp[v][fir],-1);
    rep(j,0,sz[u]-sz[v]-1){
      g[j]=f[j+fir];
      rep(k,fir+1,sz[v]-1)if (dp[v][k]&&j+fir-k>=0)
        (g[j]+=mod-g[j+fir-k]*dp[v][k]%mod)%=mod;
      (g[j]*=z)%=mod;
    }
    // rep(j,0,sz[u]-sz[v]-1)cout<<g[j]<<' ';
    // cout<<'\n';
    rep(j,0,sz[u]-sz[v]-1)if (g[j])
      rep(k,0,sz[v])if (dp[v][k]){
        ll prob=iv[j+k]*k%mod;
        // if (u==2)cout<<v<<' '<<j<<' '<<k<<'\n';
        (dp[u][k+1]+=dp[v][k]*g[j]%mod*prob)%=mod;
        (ans+=sz[v]*dp[v][k]%mod*g[j]%mod*(1+mod-prob))%=mod;
      }
  }
  // cout<<u<<' '<<ans<<'\n';
}

void solve(){
  scanf("%d",&n),ans=0;
  rep(i,1,n)G[i].clear();
  rep(i,1,n-1){
    int u,v;
    scanf("%d%d",&u,&v);
    G[u].push_back(v);
    G[v].push_back(u);
  }
  dfs(1,0);
  printf("%lld\n",ans);
}

int main(){
  ofile("recollector");
  initcomb();
  rep(i,1,200005)iv[i]=fac[i-1]*ifac[i]%mod;
  int tt;
  scanf("%d%d",&caseid,&tt);
  while (tt--)solve();
  return 0;
}