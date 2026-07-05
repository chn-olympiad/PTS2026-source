#include<bits/stdc++.h>
#define rep(i, j, k) for(int i=(j); i<=(k); i++)
#define per(i, j, k) for(int i=(j); i>=(k); i--)
#define file(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
using namespace std;
namespace DEBUG{
  template<class T> ostream& operator<<(ostream &c, vector<T> v){
    c<<'[';
    for(auto x:v) c<<x<<", ";
    c<<']';
    return c;
  }
  template<class T> void _debug(const char *s, T x){cout<<s<<'='<<x<<endl;}
  template<class T, class... Nxt> void _debug(const char *s, T x, Nxt... nxt){
    int d=0;
    while(d||*s!=',') d+=*s=='(', d-=*s==')', cout<<*s++;
    cout<<'='<<x<<',';
    _debug(s+1, nxt...);
  }
  #define debug(...) _debug(#__VA_ARGS__, __VA_ARGS__)
} using namespace DEBUG;
const int N=2003;
int C, n, m, f[N][N], rt, id[N], siz[N], fa[N];
vector<int> G[N], son[N];

//(u>v) 1
//(u<v) -1
//(u==v) 0
int cmp(int u, int v){ 
  if(son[u].empty() && son[v].empty()) return 0;
  if(son[u].empty()) return -1;
  if(son[v].empty()) return 1;
  int len=min<int>(son[u].size(), son[v].size());
  rep(i, 0, len-1){
    int x=cmp(son[u][i], son[v][i]);
    if(x!=0) return x;
  }
  if(son[u].size()<son[v].size()) return -1;
  if(son[u].size()>son[v].size()) return 1;
  return 0;
}

bool cmp_key(int u, int v){return cmp(u, v)==1;}

void dfs(int u, int pre){
  son[u].clear(), fa[u]=pre;
  for(auto v:G[u]) if(v!=pre) son[u].emplace_back(v);
  siz[u]=1;
  for(auto v:son[u]) dfs(v, u), siz[u]+=siz[v];
  sort(son[u].begin(), son[u].end(), cmp_key);
}

namespace sub1{
  const int N=1e5+3;
  int dep[N], dfn[N], st[20][N], times;
  vector<int> G[N];
  void dfs(int u, int pre){
    st[0][dfn[u]=++times]=pre, dep[u]=dep[pre]+1;
    for(auto v:G[u]) if(v!=pre) dfs(v, u);
  }
  int get(int x, int y){
    return dep[x]<dep[y]?x:y;
  }
  int getlca(int u, int v){
    if(u==v) return u;
    if((u=dfn[u])>(v=dfn[v])) swap(u, v);
    int d=__lg(v-u);
    return get(st[d][u+1], st[d][v-(1<<d)+1]);
  }
  int dis(int u, int v){
    return dep[u]+dep[v]-2*dep[getlca(u, v)];
  }
  void main(){
    rep(i, 2, n){
      int u, v;
      cin>>u>>v;
      G[u].emplace_back(v);
      G[v].emplace_back(u);
    }
    dfs(1, 0);
    rep(i, 1, __lg(n)) rep(j, 1, n-(1<<i)+1)
      st[i][j]=get(st[i-1][j], st[i-1][j+(1<<i-1)]);
    cin>>m;
    while(m--){
      int s, t, ox, oy, r;
      cin>>s>>t>>ox>>oy>>r;
      if(ox==0 && oy==0){
        cout<<(s==t)<<'\n';
      } else if(ox==1 && oy==1){
        cout<<dis(s, t)+1<<'\n';
      } else{
        cout<<1<<'\n';
      }
    }
  }
}

namespace sub2{
  const int N=1e5+3;
  using ll=unsigned long long;
  mt19937_64 rnd(34782734);
  ll A, B, tr[N], fa[N], hsh[N];
  vector<int> G[N], son[N];
  unordered_set<int> pr[N];
  ll f(ll x){ x^=A, x^=x<<3, x^=x<<7, x^=x>>10, x^=B; return x; }
  
  int cmp(int u, int v){
    if(hsh[u]==hsh[v]) return 0;
    int len=min(son[u].size(), son[v].size());
    rep(i, 0, len-1){
      int x=son[u][i], y=son[v][i];
      if(hsh[x]!=hsh[y]) return cmp(x, y);
    }
    if(son[u].size()>son[v].size()) return 1;
    else return -1;
  }

  bool cmp_key(int u, int v){
    return cmp(u, v)==1;
  }

  ll get_val(vector<int> &d){
    ll s=1;
    for(auto x:d) s+=hsh[x];
    return f(s);
  }

  void dfs1(int u, int pre){
    fa[u]=pre;
    for(auto v:G[u]) if(v!=pre){
      son[u].emplace_back(v);
      dfs1(v, u);
    } 
    sort(son[u].begin(), son[u].end(), cmp_key);
    hsh[u]=get_val(son[u]);
  }

  void dfs2(int u){
    sort(son[u].begin(), son[u].end(), cmp_key);
    int x=son[u].front();
    // if(u==3){
    //   debug(u, cmp(6, 1), cmp(1, 6), son[1], son[6], hsh[2], hsh[8]);
    //   for(auto v:son[u]) cout<<v<<' ';
    //   cout<<endl;
    // }
    for(auto v:son[u]){
      if(hsh[v]==hsh[x]){
        pr[u].emplace(v);
        // debug(u, v);
      }
    }
    vector<int> tmp=son[u];
    for(auto v:G[u]) if(v!=fa[u]){
      ll lstv=hsh[v], lstu=hsh[u];
      son[v].emplace_back(u);
      son[u].erase(find(son[u].begin(), son[u].end(), v));
      hsh[u]=get_val(son[u]);
      hsh[v]=get_val(son[v]);
      dfs2(v);
      son[v].erase(find(son[v].begin(), son[v].end(), u));
      son[u]=tmp;
      hsh[u]=lstu, hsh[v]=lstv;
    }
  }

  void main(){
    A=rnd(), B=rnd();
    rep(i, 2, n){
      int u, v;
      cin>>u>>v;
      G[u].emplace_back(v);
      G[v].emplace_back(u);
    }
    dfs1(1, 0);
    dfs2(1);
    cin>>m;
    while(m--){
      int s, t, ox, oy, r;
      cin>>s>>t>>ox>>oy>>r;
      assert(ox==0 && oy==0 && r<=2);
      if(r==1) cout<<(s==t)<<'\n';
      else cout<<(s==t || pr[s].count(t))<<'\n';
    }
    cerr<<1.0*clock()/CLOCKS_PER_SEC<<endl;
  }
}

namespace sub3{
  const int N=1e5+3;
  vector<int> G[N];
  int rt;

  int calc(int u, int v){
    if(u==v) return 1;
    if(u==rt) return 2;
    if(v==rt) return 2;
    return 3;
  }

  vector<int> get(int u, int v){
    if(u==v) return {u};
    if(u==rt || v==rt) return {u, v};
    else return {u, v, rt};
  }

  void main(){
    rep(i, 2, n){
      int u, v;
      cin>>u>>v;
      G[u].emplace_back(v);
      G[v].emplace_back(u);
    }
    rt=1;
    while(G[rt].size()==1) ++rt;
    cin>>m;
    while(m--){
      int s, t, ox, oy, r;
      cin>>s>>t>>ox>>oy>>r;
      vector<int> a, b;
      if(ox==0) a={s};
      else a=get(s, t);
      if(oy==0) b={t};
      else b=get(s, t);
      int ans=0;
      for(auto x:a) for(auto y:b) ans+=calc(x, y)<=r;
      cout<<ans<<'\n';
    }
  }
}

signed main(){
  file("industry");
  cin.tie(0)->sync_with_stdio(0);
  cin>>C>>n;
  if(C==2) return sub1::main(), 0;
  if(C==3 || C==4) return sub2::main(), 0;
  if(n>2 && C==1) return sub3::main(), 0;
  assert(n<=2000);
  rep(i, 2, n){
    int u, v;
    cin>>u>>v;
    G[u].emplace_back(v);
    G[v].emplace_back(u);
  }
  for(rt=1; rt<=n; rt++){
    dfs(rt, 0);
    rep(i, 1, n) id[i]=i;
    sort(id+1, id+n+1, cmp_key);
    rep(i, 1, n){
      if(i==1 || cmp(id[i-1], id[i])==1){
        f[rt][id[i]]=i-1;
      } else{
        f[rt][id[i]]=f[rt][id[i-1]];
      }
    }
    rep(i, 1, n) f[rt][i]++;
  }
  cin>>m;
  while(m--){
    int s, t, ox, oy, r;
    cin>>s>>t>>ox>>oy>>r;
    assert(ox==0 && oy==0);
    // debug(s, t, f[s][t]);
    cout<<(f[s][t]<=r)<<'\n';
  }
  cerr<<1.0*clock()/CLOCKS_PER_SEC<<endl;
}

// I win !