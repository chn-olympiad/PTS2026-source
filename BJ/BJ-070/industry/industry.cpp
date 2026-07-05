#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 1e5 + 5;
int p2[50];vector<int> g[N];
struct BRUT {
  int dep[N];ll dp[N];
  ll Dp(int u,int fa){
    dep[u]=dep[fa]+1;
    ll sum=0;
    for(int v:g[u]){
      if(v==fa)continue;
      sum+=Dp(v,u);
    }
    if(g[u].size()==1&&fa)sum+=p2[dep[u]];
    dp[u]=sum;for(int i=0;i<=dep[u];++i)dp[u]>>=1;
    return sum;
  }
  void sol(){
    int n;cin>>n;
    for(int i=0,u,v;i<n-1;++i)
      cin>>u>>v,g[u].push_back(v),g[v].push_back(u);
    int m;cin>>m;
    while(m--){
      int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
      Dp(s,0);int cnt=1;for(int i=1;i<=n;++i)cnt+=dp[i]>dp[t];
      cout<<(cnt<=r)<<'\n';
    }
  }
} BR;
struct TW {
  int dep[N],an[N][20];
  void dfs(int u){
    dep[u]=dep[an[u][0]]+1;for(int i=1;i<20;++i)an[u][i]=an[an[u][i-1]][i-1];
    for(int v:g[u])if(v!=an[u][0])an[v][0]=u,dfs(v);
  }
  int lca(int u,int v){
    if(dep[u]<dep[v])swap(u,v);
    for(int i=19;i>=0;--i)if(dep[an[u][i]]>=dep[v])u=an[u][i];
    if(u==v)return u;
    for(int i=19;i>=0;--i)if(an[u][i]^an[v][i])u=an[u][i],v=an[v][i];
    return an[u][0];
  }
  void sol(){
    int n;cin>>n;
    for(int i=0,u,v;i<n-1;++i)
      cin>>u>>v,g[u].push_back(v),g[v].push_back(u);
    dfs(1);
    int m;cin>>m;
    while(m--){
      int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
      if(!ox||!oy)cout<<1<<'\n';else cout<<dep[s]+dep[t]-2*dep[lca(s,t)]+1<<'\n';
    }
  }
} two;
struct on{
  int rt,d[N];
  int cal(int x,int y){
    if(x==rt)return y==rt?1:2;
    return x==y?1:(x==rt?2:3);
  }
  void sol(){
    int n;cin>>n;
    for(int i=0,u,v;i<n-1;++i)
      cin>>u>>v,++d[u],++d[v];
    for(int i=0;i<n;++i)if(d[i]==n-1)rt=i;
    int m;cin>>m;
    while(m--){
      int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
      vector<int> vec1,vec2;
      if(ox==0||s==t)vec1={s};
      else {vec1={s,t};if(s!=rt&&t!=rt)vec1.push_back(rt);}
      if(oy==0||s==t)vec2={t};
      else {vec2={s,t};if(s!=rt&&t!=rt)vec2.push_back(rt);}
      sort(vec1.begin(),vec1.end()),vec1.erase(unique(vec1.begin(),vec1.end()),vec1.end());
      sort(vec2.begin(),vec2.end()),vec2.erase(unique(vec2.begin(),vec2.end()),vec2.end());
      int cnt=0;for(int x:vec1)for(int y:vec2)cnt+=cal(x,y)<=r;
      cout<<cnt<<'\n';
    }
  }
}one;
signed main() {
  freopen("industry.in","r",stdin),freopen("industry.out","w",stdout);
  ios::sync_with_stdio(0); cin.tie(0);
  p2[0]=1;for(int i=1;i<31;++i)p2[i]=p2[i-1]<<1;
  int c;cin>>c;
  if(5<=c&&c<=8){BR.sol();return 0;}
  if(c==1){one.sol();return 0;}
  two.sol();
  return 0;
}