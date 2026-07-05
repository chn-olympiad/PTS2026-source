#include<bits/stdc++.h>
#include"starmap.h"
#define rep(i, j, k) for(int i=(j); i<=(k); i++)
#define per(i, j, k) for(int i=(j); i>=(k); i--)
#define file(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
using namespace std;
namespace DEBUG{
  template<class T> void _debug(const char *s, T x){cout<<s<<'='<<x<<endl;}
  template<class T, class... Nxt> void _debug(const char *s, T x, Nxt... nxt){
    int d=0;
    while(d||*s!=',') d+=*s=='(', d-=*s==')', cout<<*s++;
    cout<<'='<<x<<',';
    _debug(s+1, nxt...);
  }
  #define debug(...) _debug(#__VA_ARGS__, __VA_ARGS__)
} using namespace DEBUG;

void init(int C, int T){}

const int N=503;
using vec=vector<int>;
int e[N][N], n, m, k;
vector<vec> ans;
vec operator+=(vec &a, int x){return a.emplace_back(x), a;}

void push(vec d){
  sort(d.begin(), d.end());
  ans.emplace_back(d);
  rep(i, 0, k-1) rep(j, i+1, k-1) e[d[i]][d[j]]^=1;
}

void starmap(int n, int m, int k, int p, vec u, vec v){
  if(k==3){
    rep(i, 0, m-1) e[u[i]][v[i]]=1;
    vector<vec> ans;
    auto push=[&](int x, int y, int z){
      if(y>z) swap(y, z); if(x>y) swap(x, y); if(y>z) swap(y, z);
      ans.emplace_back(vec{x, y, z});
      e[x][y]^=1, e[y][z]^=1, e[x][z]^=1;
    };
    rep(i, 2, n) rep(j, i+1, n) if(!e[i][j]){
      push(1, i, j);
    }
    int x=0;
    rep(i, 2, n) if(!e[1][i]){
      if(x){
        push(1, x, i);
        x=0;
      } else x=i;
    }
    int cnt=0;
    rep(i, 1, n) rep(j, i+1, n) cnt+=e[i][j], e[i][j]=0;
    report(cnt);
    for(auto x:ans) invert(x);
    return;
  }
}