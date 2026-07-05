#include<bits/stdc++.h>
using namespace std;
ifstream fin("recollector.in");
ofstream fout("recollector.out");
using ui=unsigned int;
using uli=unsigned long long int;
template<typename T,typename F=multiplies<T>>
T fastPow(T a,uli n,T x=1,F const& f={}){
  while (n){
    if (n&1) x=f(x,a);
    a=f(a,a);
    n>>=1;
  }
  return x;
}
template<ui P>
struct modint{
  ui v;
  modint(ui x=0):v(x%P){}
  modint& operator+=(modint y){
    v+=y.v;
    if (v>=P) v-=P;
    return *this;
  }
  modint& operator-=(modint y){
    v+=P-y.v;
    if (v>=P) v-=P;
    return *this;
  }
  modint& operator*=(modint y){
    v=(uli)v*y.v%P;
    return *this;
  }
  friend modint operator+(modint x,modint y){return x+=y;}
  friend modint operator-(modint x,modint y){return x-=y;}
  friend modint operator*(modint x,modint y){return x*=y;}
  modint inv(){
    return fastPow(*this,P-2);
  }
  friend ostream& operator<<(ostream& out,modint const& x){
    return out<<x.v;
  }
};
using mi=modint<998244353>;
// using mi=double;
int main(void){
  ios::sync_with_stdio(false),cin.tie(nullptr),cout.tie(nullptr);
  vector<mi> initInv(10001);
  for (ui i=1;i<initInv.size();++i) initInv[i]=mi(i).inv();
  // for (ui i=1;i<initInv.size();++i) initInv[i]=1/mi(i);

  ui C;size_t T;fin>>C>>T;
  while (T--){
    size_t n;fin>>n;
    vector<vector<size_t>> mp(n);
    for (size_t i=1;i<n;++i){
      size_t x,y;fin>>x>>y;--x,--y;
      mp[x].emplace_back(y),mp[y].emplace_back(x);
    }
    vector<ui> sz(n);
    vector<vector<mi>> f(n);
    vector<mi> pv(n);
    auto work0=[&](auto&& self,size_t p,size_t fa=~0)->void{
      sz[p]=1;
      for (size_t i:mp[p]) if (i!=fa){
        self(self,i,p);
        sz[p]+=sz[i];
      }
      f[p].resize(sz[p]+1);
      if (sz[p]==1){
        f[p][1]=1;
        return;
      }
      vector<mi> g(sz[p]+1);
      g[0]=1;
      for (size_t i:mp[p]) if (i!=fa){
        vector<mi> h(sz[p]+1);
        for (ui j=0;j<=sz[i];++j) for (ui k=0;k<=sz[p]-sz[i];++k)
          h[k+j]+=g[k]*f[i][j];
        g=move(h);
      }
      // cerr<<p<<":";
      // for (auto i:g) cerr<<i<<' ';
      // cerr<<'\n';
      for (size_t i:mp[p]) if (i!=fa){
        vector<mi> h=g;
        {
          size_t d=0;
          while (f[i][d].v==0) ++d;
          // while (f[i][d]==0) ++d;
          auto v=f[i][d].inv();
          // auto v=1/f[i][d];
          for (size_t j=0;j+sz[i]<=sz[p];++j){
            h[j]=h[j+d]*v;
            for (size_t k=d;k<=sz[i];++k) h[j+k]-=h[j]*f[i][k];
          }
        }
        // cerr<<p<<','<<i<<':';
        // for (auto i:h) cerr<<i<<' ';
        // cerr<<'\n';
        for (size_t j=1;j<=sz[i];++j){
          for (ui k=0;k<=sz[p]-sz[i];++k){
            auto x=h[k]*initInv[k+j]*f[i][j]*j;
            pv[i]+=x;
            f[p][j+1]+=x;
          }
        }
      }
    };
    work0(work0,0);
    // for (auto& i:f){
    //   for (auto& j:i) cerr<<j<<' ';
    //   cerr<<'\n';
    // }
    // for (auto i:pv) cerr<<i<<' ';
    //   cerr<<';';
    vector<mi> ans(n);
    ans[0]=0;
    auto work1=[&](auto&& self,size_t p,size_t fa=~0)->void{
      for (size_t i:mp[p]) if (i!=fa){
        ans[i]=ans[p]+(1-pv[i]);
        self(self,i,p);
      }
    };
    work1(work1,0);
    fout<<accumulate(ans.begin(),ans.end(),mi(0))<<'\n';
  }
}