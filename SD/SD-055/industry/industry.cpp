#include<bits/stdc++.h>
using namespace std;
ifstream fin("industry.in");
ofstream fout("industry.out");
using ui=unsigned int;
using uli=unsigned long long int;
struct TreeUtils{
  vector<array<size_t,20>> jmp;
  vector<size_t> deepth;
  TreeUtils(vector<vector<size_t>> const& mp):jmp(mp.size()),deepth(mp.size()){
    jmp[0][0]=0;
    auto build=[&](auto&& self,size_t p,size_t fa=~0)->void{
      for (size_t i:mp[p]) if (i!=fa){
        jmp[i][0]=p;
        deepth[i]=deepth[p]+1;
        self(self,i,p);
      }
    };
    build(build,0);
    for (ui t=1;t<20;++t) for (size_t i=0;i<mp.size();++i)
      jmp[i][t]=jmp[jmp[i][t-1]][t-1];
  };
  size_t lca(size_t px,size_t py){
    size_t x=px,y=py;
    if (deepth[x]<deepth[y]) swap(x,y);
    for (ui t=19;t<20;--t) if (deepth[x]-deepth[y]>=(1u<<t)) x=jmp[x][t];
    if (x==y) return x;
    for (ui t=19;t<20;--t) if (jmp[x][t]!=jmp[y][t]) x=jmp[x][t],y=jmp[y][t];
    return jmp[x][0];
  }
  size_t dist(size_t x,size_t y){
    return deepth[x]+deepth[y]-deepth[lca(x,y)]*2;
  }
};
int main(void){
  ios::sync_with_stdio(false),cin.tie(nullptr),cout.tie(nullptr);
  size_t C;fin>>C;
  size_t n;fin>>n;
  vector<vector<size_t>> mp(n);
  for (size_t i=1;i<n;++i){
    size_t x,y;fin>>x>>y;--x,--y;
    mp[x].emplace_back(y),mp[y].emplace_back(x);
  }
  size_t m;fin>>m;
  if (C==1){
    size_t rt=[&](){
      size_t p=0;
      while (p<n&&mp[p].size()<n-1) ++p;
      return p;
    }();
    auto calc=[&](size_t x,size_t y)->ui{
      if (x==rt) return y==rt?0:1;
      else return y==x?0:y==rt?1:2;
    };
    while (m--){
      size_t s,t;bool ox,oy;ui r;fin>>s>>t>>ox>>oy>>r;--s,--t;
      set<size_t> ch={s,t};
      if (s!=t) ch.emplace(rt);
      auto sx=ox?ch:set<size_t>{{s}}, sy=oy?ch:set<size_t>{{t}};
      uli ans=0;
      for (auto x:sx) for (auto y:sy) if (calc(x,y)<r) ++ans;
      fout<<ans<<'\n';
    }
  }
  else if (C==2){
    TreeUtils treeUtils(mp);
    while (m--){
      size_t s,t;bool ox,oy;ui r;fin>>s>>t>>ox>>oy>>r;--s,--t;
      fout<<(ox&&oy?treeUtils.dist(s,t)+1:ox||oy?1:s==t)<<'\n';
    }
  }else if (C>=5&&C<=11){
    while (m--){
      size_t s,t;bool ox,oy;ui r;fin>>s>>t>>ox>>oy>>r;--s,--t;
      vector<vector<size_t>> tree(n);
      auto cmp=[&](auto&& self,size_t x,size_t y)->int{
        if (x==y) return 0;
        for (size_t i=0;i<tree[x].size()&&i<tree[y].size();++i){
          auto d=self(self,tree[x][i],tree[y][i]);
          if (d) return d;
        }
        return tree[x].size()<tree[y].size()?-1:tree[x].size()>tree[y].size()?1:0;
      };
      auto scmp=[&](size_t x,size_t y){return cmp(cmp,x,y)>0;};
      auto build=[&](auto&& self,size_t p,size_t fa=~0)->void{
        for (size_t i:mp[p]) if (i!=fa){
          self(self,i,p);
          tree[p].emplace_back(i);
        }
        sort(tree[p].begin(),tree[p].end(),scmp);
      };
      build(build,s);
      ui x=0;
      for (size_t i=0;i<n;++i) if (scmp(i,t)) ++x;
      fout<<(x<r)<<'\n';
    }
  }
}