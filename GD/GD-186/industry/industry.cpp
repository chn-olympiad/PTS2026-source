#include<bits/stdc++.h>
using namespace std;
int type,n,m;
namespace subtask1{
  int deg[100005],rt;
  vector<int>getpath(int s,int t){
    if(s==t)return vector<int>(1,s);
    vector<int>p;
    p.push_back(s),p.push_back(t);
    if(s!=rt&&t!=rt)p.push_back(rt);
    return p;
  }
  int calc(int u,int v){
    if(u==v)return 1;
    if(u==rt)return 2;
    if(v==rt)return 2;
    return 3;
  }
  void solve(){
    cin>>n;
    for(int i=1,u,v;i<n;i++)cin>>u>>v,deg[u]++,deg[v]++;
    for(int i=1;i<=n;i++)if(deg[i]==n-1)rt=i;
    cin>>m;
    for(int i=1,s,t,ox,oy,r;i<=m;i++){
      cin>>s>>t>>ox>>oy>>r;
      vector<int>path=getpath(s,t),p=ox?path:vector<int>(1,s),q=oy?path:vector<int>(1,t);
      int ans=0;
      for(int j=0;j<p.size();j++)for(int k=0;k<q.size();k++)if(calc(p[j],q[k])<=r)ans++;
      cout<<ans<<'\n';
    }
  }
}
namespace subtask2{
  int dfn[100005],d,minn[100005][20],dep[100005];
  vector<int>e[100005];
  void dfs(int pos,int fa,vector<int>e[]){
    minn[dfn[pos]=++d][0]=fa,dep[pos]=dep[fa]+1;
    for(int i=0;i<e[pos].size();i++)if(e[pos][i]!=fa)dfs(e[pos][i],pos,e);
  }
  int cmpdfn(int a,int b){
    return dfn[a]<dfn[b]?a:b;
  }
  void init(int s,vector<int>e[]){
    dfs(s,0,e);
    for(int j=1;1<<j<=d;j++)for(int i=1;i<=d-(1<<j)+1;i++)minn[i][j]=cmpdfn(minn[i][j-1],minn[i+(1<<(j-1))][j-1]);
  }
  int lca(int u,int v){
    if(u==v)return u;
    u=dfn[u],v=dfn[v];
    if(u>v)swap(u,v);
    return u++,cmpdfn(minn[u][__lg(v-u+1)],minn[v-(1<<__lg(v-u+1))+1][__lg(v-u+1)]);
  }
  void solve(){
    cin>>n;
    for(int i=1,u,v;i<n;i++)cin>>u>>v,e[u].push_back(v),e[v].push_back(u);
    init(1,e),cin>>m;
    for(int i=1,s,t,ox,oy,r;i<=m;i++){
      cin>>s>>t>>ox>>oy>>r;
      if(!ox||!oy)cout<<1<<'\n';
      else cout<<dep[s]+dep[t]-2*dep[lca(s,t)]+1<<'\n';
    }
  }
}
int main(){
  freopen("industry.in","r",stdin);
  freopen("industry.out","w",stdout);
  cin>>type;
  if(type==1)subtask1::solve();
  else subtask2::solve();
  return 0;
}
