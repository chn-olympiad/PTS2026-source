#include<bits/stdc++.h>
#define rep(i, a, b) for (int i=(a),i##__END__=(b);i<=i##__END__;++i)
#define drep(i, a, b) for (int i=(a),i##__END__=(b);i>=i##__END__;--i)
using namespace std;
using ll = long long;
using ull = unsigned long long;

void ofile(string s){
  freopen((s+".in").c_str(),"r",stdin);
  freopen((s+".out").c_str(),"w",stdout);
}

int caseid;

int n,q,dep[100010],top[100010],hson[100010],fa[100010],sz[100010];
vector<int>G[100010],E[100010];

void dfs1(int u,int p){
  fa[u]=p,sz[u]=1,dep[u]=dep[p]+1;
  for (auto v:G[u])if (v^p){
    dfs1(v,u);
    sz[u]+=sz[v];
    if (sz[v]>sz[hson[u]])hson[u]=v;
  }
}
void dfs2(int u,int t){
  top[u]=t;
  if (hson[u]){
    dfs2(hson[u],t);
    for (auto v:G[u])if (v!=fa[u]&&v!=hson[u])dfs2(v,v);
  }
}
int lca(int u,int v){
  while (top[u]^top[v]){
    if (dep[top[u]]<dep[top[v]])swap(u,v);
    u=fa[top[u]];
  }
  return dep[u]<dep[v]?u:v;
}

void solve1(){
  scanf("%d",&q);
  while (q--){
    int s,t,o1,o2,r;
    scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
    if (o1&&o2)printf("%d\n",dep[s]+dep[t]-2*dep[lca(s,t)]+1);
    else if (!o1&&!o2)printf("%d\n",s==t?1:0);
    else puts("1");
  }
}
int rk[2010][2010],mxd[2010],nf[2010];
unsigned long long hsh[2010];
unsigned long long splitmix64(unsigned long long x){
  constexpr static unsigned long long salt=0xb763ef0cbc6fe307;
  x^=salt,x^=x>>11,x^=x<<19,x^=x>>29,x^=x<<41,x^=x>>53,x^=salt;
  return x;
}
void dfs(int u,int p){
  mxd[u]=1,hsh[u]=1,nf[u]=p;
  vector<int>nxtg;
  for (auto v:G[u])if (v^p){
    dfs(v,u);
    nxtg.push_back(v);
    hsh[u]+=splitmix64(hsh[v]);
    mxd[u]=max(mxd[u],mxd[v]+1);
  }
  G[u].swap(nxtg);
}
int cmp(int u,int v){
  if (hsh[u]==hsh[v])return 0;
  if (mxd[u]^mxd[v])return mxd[u]<mxd[v]?-1:1;
  rep(i,0,min(G[u].size()-1,G[v].size()-1)){
    if (int z=cmp(G[u][i],G[v][i]))return z;
  }
  return G[u].size()<G[v].size()?-1:1;
}
void dfss(int u,int p){
  for (auto v:G[u])if (v^p)dfss(v,u);
  sort(G[u].begin(),G[u].end(),[&](int x,int y){
    return cmp(x,y)>0;
  });
}
void solvebf(){
  rep(i,1,n){
    rep(j,1,n)E[j]=G[j];
    dfs(i,0);
    dfss(i,0);
    vector<int>vec;
    rep(i,1,n)vec.push_back(i);
    sort(vec.begin(),vec.end(),[&](int x,int y){
      return cmp(x,y)>0;
    });
    assert(vec[0]==i);
    rk[i][i]=1;
    rep(j,1,n-1)rk[i][vec[j]]=!cmp(vec[j-1],vec[j])?rk[i][vec[j-1]]:j+1;
    rep(j,1,n)G[j]=E[j];
  }
  scanf("%d",&q);
  while (q--){
    int s,t,o1,o2,r;
    scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
    printf("%d\n",rk[s][t]<=r?1:0);
  }
}
void solvestar(){
  int x=0;
  rep(i,1,n)if ((int)G[i].size()>1)x=i;
  scanf("%d",&q);
  while (q--){
    int s,t,o1,o2,r,ans=0;
    scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
    auto getpath=[&](int u,int v)->vector<int>{
      if (u==v)return {u};
      else if (u==x||v==x)return {u,v};
      else return {u,x,v};
    };
    vector<int>v1={s},v2={t};
    if (o1)v1=getpath(s,t);
    if (o2)v2=getpath(s,t);
    for (auto u:v1)for (auto v:v2){
      if (u==v)++ans;
      else if (u==x||v==x)ans+=r>=2;
      else ans+=r>=3;
    }
    printf("%d\n",ans);
  }
}

int main(){
  ofile("industry");
  scanf("%d",&caseid);
  scanf("%d",&n);
  rep(i,1,n-1){
    int u,v;
    scanf("%d%d",&u,&v);
    G[u].push_back(v);
    G[v].push_back(u);
  }
  dfs1(1,0),dfs2(1,1);
  if (caseid==2)solve1();
  if (5<=caseid&&caseid<=8)solvebf();
  if (caseid==1)solvestar();
  return 0;
}