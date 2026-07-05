// SXOI2026@shinzanmono
#include<iostream>
#include<algorithm>
#include<set>
using ll=long long;
const int sz=1e5+10;
const int lgsz=std::__lg(sz)+5;
std::basic_string<int>graph[sz];
int dep[sz],C,n,q,f[sz][lgsz],mdep[sz],size[sz],msz[sz];
void dfs(int u,int fau){
  mdep[u]=dep[u]=dep[fau]+1,f[u][0]=fau,size[u]=1;
  for(int i=1;i<=std::__lg(dep[u]);i++)f[u][i]=f[f[u][i-1]][i-1];
  for(int v:graph[u]){
    if(v==fau)continue;
    dfs(v,u);
    mdep[u]=std::max(mdep[u],mdep[v]);
    size[u]+=size[v];
    msz[u]=std::max(msz[u],size[v]);
  }
  msz[u]=std::max(msz[u],n-size[u]);
}
int lca(int u,int v){
  if(dep[u]>dep[v])std::swap(u,v);
  while(dep[u]<dep[v])v=f[v][std::__lg(dep[v]-dep[u])];
  if(u==v)return u;
  for(int i=std::__lg(dep[u]);i>=0;i--)
    if(f[u][i]!=f[v][i])u=f[u][i],v=f[v][i];
  return f[u][0];
}
int dis(int u,int v){
  return dep[u]+dep[v]-dep[lca(u,v)]-dep[f[lca(u,v)][0]];
}
int F[2010][2010],w[sz];
std::basic_string<int>pt[sz];
std::multiset<int,std::greater<int>>S[sz];
int main(){
  freopen("industry.in","r",stdin);
  freopen("industry.out","w",stdout);
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cin>>C>>n;
  for(int i=1,u,v;i<n;i++)std::cin>>u>>v,graph[u]+=v,graph[v]+=u;
  if(C==1){
    int x=0;
    for(int i=1;i<=n;i++)if(graph[i].size()==n-1)x=i;
    std::cin>>q;
    while(q--){
      int s,t,ox,oy,r;
      std::cin>>s>>t>>ox>>oy>>r;
      if(s==t){
        std::cout<<"1\n";
        continue;
      }
      if(s==x||t==x){
        if(ox==1&&oy==1)std::cout<<(r==1?"2\n":"4\n");
        else if(ox==0&&oy==0)std::cout<<(r>=2)<<"\n";
        else std::cout<<(r>=2)+1<<"\n";
      }
      if(s!=x&&t!=x){
        if(ox==1&&oy==1){
          if(r==1)std::cout<<"3\n";
          else if(r==2)std::cout<<"7\n";
          else std::cout<<"9\n";
        }else if(ox==1||oy==1)std::cout<<std::min(r,3)<<"\n";
        else std::cout<<(r>=3)<<"\n";
      }
    }
    return 0;
  }
  if(C==2){
    dfs(1,0);
    std::cin>>q;
    while(q--){
      int s,t,ox,oy,r;
      std::cin>>s>>t>>ox>>oy>>r;
      if(s==t)std::cout<<"1\n";
      else std::cout<<(ox+oy<=1?ox+oy:dis(s,t))<<"\n";
    }
    return 0;
  }
  if(C==3||C==4){
    dfs(1,0);
    std::cin>>q;
    while(q--){
      int s,t,ox,oy,r;
      std::cin>>s>>t>>ox>>oy>>r;
      if(dis(s,t)>2)std::cout<<"0\n";
      else{
        if(f[s][0]==t)std::cout<<(msz[s]==n-size[s])<<"\n";
        else std::cout<<(msz[s]==size[t])<<"\n";
      }
    }
    return 0;
  }
  for(int x=1;x<=n;x++){
    dfs(x,0);
    int N=1;
    for(int i=1;i<=n;i++)pt[i].clear();
    for(int i=1;i<=n;i++)pt[mdep[i]-dep[i]]+=i;
    for(int x:pt[0])w[x]=1,S[f[x][0]].insert(1);
    for(int i=1;i<=n;i++){
      if(pt[i].empty())continue;
      std::sort(pt[i].begin(),pt[i].end(),[](int x,int y){return S[x]>S[y];});
      w[pt[i][0]]=++N;
      for(int j=1;j<pt[i].size();j++)
        w[pt[i][j]]=S[pt[i][j]]==S[pt[i][j-1]]?N:++N;
      for(int x:pt[i]){
        if(S[f[x][0]].size()<S[x].size())std::swap(S[x],S[f[x][0]]);
        for(int y:S[x])S[f[x][0]].insert(y);
        S[x].clear();
      }
    }
    for(int i=1;i<=n;i++)F[x][i]=w[i];
    std::sort(w+1,w+n+1);
    for(int i=1;i<=n;i++)F[x][i]=std::upper_bound(w+1,w+n+1,F[x][i])-w-1,F[x][i]=n-F[x][i]+1;
  }
  std::cin>>q;
  while(q--){
    int s,t,ox,oy,r;
    std::cin>>s>>t>>ox>>oy>>r;
    if(ox==1||oy==1)std::cout<<1ll*std::min(dis(s,t),r)*dis(s,t)<<"\n";
    else std::cout<<(F[s][t]<=r)<<"\n";
  }
  return 0;
}