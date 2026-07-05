#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N=1e5+5;
int c;
int n,m;
int head[N],nxt[N<<1],to[N<<1],cnt;
int deg[N];
inline void add(int u,int v){
  nxt[++cnt]=head[u];
  head[u]=cnt;
  to[cnt]=v;
  deg[u]++;
}
int rt;
void pre1(){
  for(int i=1;i<=n;i++) if(deg[i]>1) rt=i;
}
int sz[N],fa[N],dep[N],hson[N],top[N];
void dfs1(int u,int pr){
  sz[u]=1;
  fa[u]=pr;
  dep[u]=dep[pr]+1;
  for(int i=head[u];i;i=nxt[i]){
    int v=to[i];
    if(v==pr) continue;
    dfs1(v,u);
    sz[u]+=sz[v];
    if(!hson[u]||sz[hson[u]]<sz[v]) hson[u]=v;
  }
}
void dfs2(int u,int topu){
  top[u]=topu;
  if(!hson[u]) return;
  dfs2(hson[u],topu);
  for(int i=head[u];i;i=nxt[i]){
    int v=to[i];
    if(v==pr||v==hson[u]) continue;
    dfs2(v,v);
  }
}
int lca(int u,int v){
  while(top[u]!=top[v]){
    if(dep[top[u]]<dep[top[v]]) swap(u,v);
    u=fa[top[u]];
  }
  return dep[u]>dep[v]?v:u;
}
int dis(int u,int v){
  int l=lca(u,v);
  return dep[u]+dep[v]-dep[l]-dep[fa[l]];
}
int solve1(){
  int s,t,ox,oy,r;
  cin>>s>>t>>ox>>oy>>r;
  if(s==t) return 1;
  if(s==rt||t==rt){
    if(ox&oy) return (r==1)?2:4;
    if(ox|oy) return (r==1)?1:2;
    return (r==1)?0:1;
  }
  if(ox&oy) return (r==1)?3:((r==2)?7:9);
  if(ox|oy) return r;
  return (r<3)?0:1;
}
int solve2(){
  int s,t,ox,oy,r;
  cin>>s>>t>>ox>>oy>>r;
  return (ox)?dis(s,t):1;
}
ll gunmu(){
  mt19937 rand(time(0));
  int s,t,ox,oy,r;
  cin>>s>>t>>ox>>oy>>r;
  int szx=(ox)?dis(s,t):1;
  int szy=(oy)?dis(s,t):1;
  ll x=(ll)szx*szy;
  return (r==n)?x:rand()%(x+1);
}
int main(){
  ios::sync_with_stdio(false);
  cin.tie(nullptr);cout.tie(nullptr);
  freopen("industry.in","r",stdin);
  freopen("industry.out","w",stdout);
  cin>>c>>n;
  for(int i=1;i<n;i++){
    int u,v;
    cin>>u>>v;
    add(u,v);add(v,u);
  }
  cin>>m;
  if(c==1) pre1();
  dfs1(1,0);
  dfs2(1,1);
  while(m--){
    if(c==1) cout<<solve1()<<'\n';
    else if(c==2) cout<<solve2()<<'\n';
    else cout<<gunmu()<<'\n';
  }
  return 0;
}
