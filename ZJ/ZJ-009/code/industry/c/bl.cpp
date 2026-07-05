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
int C, n, m, f[N][N], rt, id[N];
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
  son[u].clear();
  for(auto v:G[u]) if(v!=pre) son[u].emplace_back(v);
  for(auto v:son[u]) dfs(v, u);
  sort(son[u].begin(), son[u].end(), cmp_key);
}

signed main(){
  file("industry");
  cin.tie(0)->sync_with_stdio(0);
  cin>>C>>n;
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
    // if(rt==3){
    //   debug(rt);
    //   cout<<"debug id:  ";
    //   rep(i, 1, n) cout<<id[i]<<' '; cout<<endl;
    //   rep(i, 1, n) debug(i, son[i]);
    //   rep(i, 1, n) rep(j, 1, n) debug(i, j, cmp(i, j));
    // }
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