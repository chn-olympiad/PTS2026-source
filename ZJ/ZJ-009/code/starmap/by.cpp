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

using ll=long long;

const int N=10, M=1e7+3;
using vec=vector<int>;
int n, m, k, id[N][N], u[100], v[100], tot, pre[M], ans;
ll st[M];
unordered_set<ll> s;
vector<ll> d;
bool bit(ll s, int k){return s>>k&1;}
int pop(ll s){return __builtin_popcountll(s);}

ll trans(ll s){
  static int id[N], p[N], d[N];
  vector<pair<int, int>> e;
  rep(i, 0, m-1) if(bit(s, i)){
    e.emplace_back(u[i], v[i]);
    d[u[i]]++, d[v[i]]++;
  }
  rep(i, 1, n) id[i]=i;
  sort(id+1, id+n+1, [&](int x, int y){return d[x]<d[y];});
  rep(i, 1, n) p[id[i]]=i;
  ll t=0;
  for(auto [u, v]:e){
    int x=p[u], y=p[v];
    if(x>y) swap(x, y);
    t|=1ll<<::id[x][y];
  }
  return t;
}

vector<int> get(ll s){
  vector<int> d;
  rep(i, 0, m-1) if(bit(s, i)){
    d.emplace_back(u[i]);
    d.emplace_back(v[i]);
  }
  sort(d.begin(), d.end()), d.erase(unique(d.begin(), d.end()), d.end());
  return d;
}

void starmap(int N, int M, int K, int P, vec U, vec V){
  n=N, m=M, k=K;
  if(k==3){
    constexpr int N=503;
    static bool e[N][N];
    rep(i, 0, M-1) e[U[i]][V[i]]=1;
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
  if(n<=8){
    m=0;
    memset(id, -1, sizeof id);
    rep(i, 1, n) rep(j, i+1, n){
      id[i][j]=m;
      u[m]=i, v[m]=j;
      m++;
    }
    ll nw=0;
    rep(i, 0, M-1) nw|=1ll<<id[u[i]][v[i]];
    rep(s, 0, (1<<n)-1) if(pop(s)==k){
      vector<int> a;
      rep(i, 0, n-1) if(bit(s, i)) a.emplace_back(i+1);
      ll x=0;
      rep(i, 0, k-1) rep(j, i+1, k-1) x^=1ll<<id[a[i]][a[j]];
      d.emplace_back(x);
    }
    tot=1;
    queue<int> q;
    st[1]=nw, q.emplace(1);
    while(!q.empty()){
      int u=q.front(); q.pop();
      if(pop(st[u])>pop(st[ans])) ans=u;
      for(auto x:d){
        ll t=trans(t);
        if(s.count(t)) continue;
        int v=++tot;
        st[v]=x, pre[v]=u;
        q.emplace(v);
        s.emplace(x);
      }
    }
    report(pop(st[ans]));
    // for(int u=ans; u!=1; u=pre[u]){
    //   ll x=st[u]^st[pre[u]];
    //   invert(get(x));
    // }
  }
}