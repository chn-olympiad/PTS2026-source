#include<bits/stdc++.h>
using namespace std;
#define pb push_back
const int N=1e5+5;
int c,n,m;
namespace juhua{
  int cnt[N],zx,X[5],Y[5];
  int f(int x,int y){
    if(x==zx){
      if(y==zx) return 1;
      return 2;
    }
    else{
      if(y==x) return 1;
      else if(y==zx) return 2;
      else return 3;
    }
  }
  void main(){
    cin>>n;
    for(int i=1;i<n;i++){
      int u,v;cin>>u>>v;
      ++cnt[u],++cnt[v];
    }
    for(int i=1;i<=n;i++){
      if(cnt[i]==n-1) zx=i;
    }
    cin>>m;
    for(int i=1;i<=m;i++){
      int s,t,ox,oy,r,cntx=0,cnty=0;
      cin>>s>>t>>ox>>oy>>r;
      X[++cntx]=s,Y[++cnty]=t;
      if(ox){
        if(s!=t && s!=zx) X[++cntx]=zx;
        if(s!=t && t!=zx) X[++cntx]=t;
      }
      if(oy){
        if(s!=t && t!=zx) Y[++cnty]=zx;
        if(s!=t && s!=zx) Y[++cnty]=s;
      }
      int ans=0;
      for(int u=1;u<=cntx;u++){
        for(int v=1;v<=cnty;v++){
          ans+=(f(X[u],Y[v])<=r);
        }
      }
      cout<<ans<<'\n';
    }    
    return ;
  }
}
namespace rwei1{
  vector<int>ve[N];
  int dis[N],dp[N][20],dep[N];
  void dfs(int x,int fa){
    dp[x][0]=fa,dep[x]=dep[fa]+1;
    for(int i=1;i<=19;i++) dp[x][i]=dp[dp[x][i-1]][i-1];
    for(auto y:ve[x]){
      if(y==fa) continue;
      dis[y]=dis[x]+1,dfs(y,x);
    }
    return ;
  }
  int lca(int x,int y){
    if(x==y) return x;
    if(dep[x]<dep[y]) swap(x,y);
    for(int i=19;i>=0;i--){
      if(dep[dp[x][i]]>=dep[y]) x=dp[x][i];
    }
    if(x==y) return x;
    for(int i=19;i>=0;i--){
      if(dp[x][i]!=dp[y][i]) x=dp[x][i],y=dp[y][i];
    }
    return dp[x][0];
  }
  void main(){
    cin>>n;
    for(int i=1;i<n;i++){
      int u,v;cin>>u>>v;
      ve[u].pb(v),ve[v].pb(u);
    } 
    dfs(1,0);
    cin>>m; 
    for(int i=1;i<=m;i++){
      int s,t,ox,oy,r;
      cin>>s>>t>>ox>>oy>>r;
      if(ox==0 && oy==0) cout<<(s==t)<<'\n';
      else if(ox==1 && oy==1) cout<<dis[s]+dis[t]-2*dis[lca(s,t)]+1<<'\n';
      else cout<<1<<'\n';
    }
    return ;
  }
}
int main(){
  freopen("industry.in","r",stdin);
  freopen("industry.out","w",stdout);
  ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
  cin>>c;
  if(c==1) juhua::main();
  if(c==2) rwei1::main();
  return 0;
}