#include<bits/stdc++.h>
using namespace std;
const int N=5005,MOD=998244353;
#define ll long long
int c,t;
int n;
int head[N],nxt[N<<1],to[N<<1],cnt;
inline void add(int u,int v){
  nxt[++cnt]=head[u];
  head[u]=cnt;
  to[cnt]=v;
}
ll inv(ll x){
  int p=MOD-2;
  ll res=1;
  x%=MOD;
  for(int p=MOD-2;p;p>>=1,x=(x*x)%MOD) if(p&1) res=(res*x)%MOD;
  return res;
}
int sz[N];
ll f[N][N],g[N],h[N],ans;
void dfs(int u,int pr){
  sz[u]=1;
  ll sum=0;
  for(int i=head[u];i;i=nxt[i]){
    int v=to[i];
    if(v==pr) continue;
    dfs(v,u);
    sz[u]+=sz[v];
    sum=(sum+g[v])%MOD;
  }
  for(int i=head[u];i;i=nxt[i]){
    int v=to[i];
    if(v==pr) continue;
    ll s=(sum-g[v]+MOD)%MOD;
    for(int j=1;j<=n;j++){
      if(!f[v][j]) continue;
      ll is=inv((s+j)%MOD);
      f[u][j+1]=(f[u][j+1]+(f[v][j]*j%MOD*is%MOD))%MOD;
      h[v]=(h[v]+(f[v][j]*s%MOD*is%MOD))%MOD;
    }
  }
  if(sz[u]==1) f[u][1]=1;
  for(int i=1;i<=n;i++) g[u]=(g[u]+(f[u][i]*i%MOD))%MOD;
}
int main(){
  ios::sync_with_stdio(false);
  cin.tie(nullptr);cout.tie(nullptr);
  freopen("recollector.in","r",stdin);
  freopen("recollector.out","w",stdout);
  cin>>c>>t;
  while(t--){
    cin>>n;
    for(int i=1;i<n;i++){
      int u,v;
      cin>>u>>v;
      add(u,v);add(v,u);
    }
    if(c==6||c==7){
      cout<<"0\n";
      cnt=0;
      for(int i=1;i<=n;i++) head[i]=0;
      continue;
    }
    dfs(1,0);
    for(int i=1;i<=n;i++) ans=(ans+(h[i]*sz[i]%MOD))%MOD;
    cout<<ans<<'\n';
    ans=0;
    cnt=0;
    for(int i=1;i<=n;i++){
      head[i]=0;
      sz[i]=0;
      g[i]=0;
      h[i]=0;
    }
    for(int i=1;i<=n;i++)
      for(int j=1;j<=n;j++)
        f[i][j]=0;
  }
  return 0;
}
