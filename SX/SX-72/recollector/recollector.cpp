// SXOI2026@shinzanmono
#include<iostream>
#include<algorithm>
using ll=long long;
const int sz=5010;
const ll mod=998244353;
ll qpow(ll base,ll exp){
  ll ans=1;
  while(exp!=0){
    if(exp&1)ans=ans*base%mod;
    base=base*base%mod,exp>>=1;
  }
  return ans;
}
std::basic_string<int>graph[sz];
ll p[sz][sz],inv[sz],f[sz][sz],g[sz],ans;
int size[sz];
void dfs(int u,int fau){
  size[u]=1,f[u][0]=1;
  if(graph[u].size()==1)return p[u][1]=1,void();
  for(int v:graph[u]){
    if(v==fau)continue;
    dfs(v,u);
    std::fill(g,g+size[u]+size[v]+1,0);
    for(int i=0;i<=size[u];i++)
      for(int j=1;j<=size[v];j++)g[i+j]=(g[i+j]+f[u][i]*p[v][j])%mod;
    size[u]+=size[v];
    std::copy(g,g+size[u]+1,f[u]);
  }
  if(graph[u].size()==2){
    int v=graph[u][0]!=fau?graph[u][0]:graph[u][1];
    for(int i=1;i<=size[v];i++)p[u][i+1]=p[v][i];
    return;
  }
  for(int v:graph[u]){
    if(v==fau)continue;
    int K=1;
    while(p[v][K]==0)K++;
    ll invp=qpow(p[v][K],mod-2);
    size[u]-=size[v];
    ll P=0;
    for(int i=1;i<=size[u];i++){
      g[i]=f[u][i+K];
      for(int j=std::min(size[v],i+K-1);j>K;j--)g[i]=(g[i]-g[i+K-j]*p[v][j]%mod+mod)%mod;
      g[i]=g[i]*invp%mod;
      for(int j=1;j<=size[v];j++){
        ll curp=g[i]*p[v][j]%mod*inv[i+j]%mod*j;
        P=(P+curp)%mod,p[u][j+1]=(p[u][j+1]+curp)%mod;
      }
    }
    ans=(ans+size[v]*(mod-P+1))%mod,size[u]+=size[v];
  }
}
int main(){
  freopen("recollector.in","r",stdin);
  freopen("recollector.out","w",stdout);
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int c,t;
  std::cin>>c>>t;
  while(t--)[]{
    int n;
    std::cin>>n;
    for(int i=1;i<=n;i++)inv[i]=qpow(i,mod-2);
    for(int i=1;i<=n;i++)graph[i].clear();
    for(int i=1;i<=n;i++)std::fill(f[i],f[i]+n+1,0);
    for(int i=1;i<=n;i++)std::fill(p[i],p[i]+n+1,0);
    for(int i=1,u,v;i<n;i++)std::cin>>u>>v,graph[u]+=v,graph[v]+=u;
    graph[1]+=0;
    ans=0,dfs(1,0);
    std::cout<<ans<<"\n";
  }();
  return 0;
}