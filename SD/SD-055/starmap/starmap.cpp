#include<bits/stdc++.h>
#include<tr2/dynamic_bitset>
#include"starmap.h"
using namespace std;
using ui=unsigned int;
using uli=unsigned long long int;
using ulli=__uint128_t;
void init(int, int) {
  return;
}
void starmap(int N,int M,int K,int,std::vector<int> U,std::vector<int> V) {
  size_t n=N,m=M,k=K;
  // if (k==3){
  if (false){
    vector<tr2::dynamic_bitset<>> mp(n,tr2::dynamic_bitset<>(n));
    for (size_t i=0;i<n;++i){
      mp[i].flip();
      mp[i].flip(i);
    }
    auto flipEdge=[&](size_t x,size_t y){
      assert(x!=y);
      mp[x].flip(y),mp[y].flip(x);
    };
    for (size_t i=0;i<m;++i) flipEdge(U[i]-1,V[i]-1);
    vector<vector<size_t>> ans;
    while (true){
      size_t z=0;
      while (z<n&&mp[z].count()<2) ++z;
      if (z==n) break;
      size_t x=mp[z].find_first(),y=mp[z].find_next(x);
      ans.push_back({z,x,y});
      flipEdge(z,x),flipEdge(z,y),flipEdge(x,y);
    }
    uli s=0;
    for (auto const& i:mp) s+=n-i.count();
    report((s-n)/2);
    for (auto const& i:ans){
      vector<int> res(i.begin(),i.end());
      for (auto& j:res) ++j;
      invert(res);
    }
  }else{
    vector<vector<ui>> d(n,vector<ui>(n,-1));
    ui cnt=0;
    for (size_t i=0;i<n;++i) for (size_t j=i+1;j<n;++j)
      d[i][j]=cnt++;
    ui g=0;
    for (size_t i=0;i<m;++i) g|=1ull<<(d[min(U[i],V[i])-1][max(U[i],V[i])-1]);
    array<ui,32> base={};
    array<ulli,32> eles={};
    cnt=0;
    for (ui b=0;b<(1u<<n);++b) if (__builtin_popcount(b)==k){
      ui x=0;
      ulli ele=0;
      ele|=(ulli)1<<(cnt++);
      for (size_t i=0;i<n;++i) if ((b>>i)&1u)
        for (size_t j=i+1;j<n;++j) if ((b>>j)&1u)
          x|=1ull<<d[i][j];
      for (ui t=31;t<32;--t) if ((x>>t)&1u){
        if (base[t]) x^=base[t],ele^=eles[t];
        else{
          base[t]=x;
          eles[t]=ele;
          break;
        }
      }
    }
    vector<ui> vbase;
    for (ui t=0;t<32;++t) if (base[t]) vbase.emplace_back(t);
    ui ans=__builtin_popcount(g);
    ulli anse=0;
    ui x=g;
    ulli ele=0;
    auto dfs=[&](auto&& self,ui dv)->void{
      if (dv==vbase.size()){
        if (__builtin_popcount(x)>ans)
          ans=__builtin_popcount(x),anse=ele;
        return;
      }
      self(self,dv+1);
      x^=base[vbase[dv]],ele^=eles[vbase[dv]];
      self(self,dv+1);
      x^=base[vbase[dv]],ele^=eles[vbase[dv]];
    };
    dfs(dfs,0);
    report(ans);
    cnt=0;
    for (ui b=0;b<(1u<<n);++b) if (__builtin_popcount(b)==k)
      if ((anse>>(cnt++))&1){
        vector<int> r;
        for (size_t i=0;i<n;++i) if ((b>>i)&1u) r.emplace_back(i+1);
        invert(r);
      }
  }
}
