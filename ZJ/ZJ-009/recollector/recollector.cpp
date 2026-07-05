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
    while(d || *s!=',') d+=*s=='(', d-=*s==')', cout<<*s++;
    cout<<'='<<x<<',';
    _debug(s+1, nxt...);
  }
  #define debug(...) _debug(#__VA_ARGS__, __VA_ARGS__)
} using namespace DEBUG;
using poly=vector<int>;
#define siz(x) (int)x.size()
const int N=5003, mod=998244353;

poly operator*(poly a, poly b){
  if(a.empty() || b.empty()) return poly{0};
  poly c(siz(a)+siz(b)-1);
  rep(i, 0, siz(a)-1) rep(j, 0, siz(b)-1)
    c[i+j]=(c[i+j]+1ll*a[i]*b[j])%mod;
  return c;
}

poly operator+(poly a, poly b){
  if(siz(a)<siz(b)) a.swap(b);
  rep(i, 0, siz(b)-1) a[i]=(a[i]+b[i])%mod;
  return a;
}

int power(int k, int e){
  int res=1;
  for(; e; e>>=1, k=1ll*k*k%mod) if(e&1) res=1ll*res*k%mod;
  return res;
}

poly operator/(poly a, poly b){
  // assert(count(b.begin(), b.end(), 0)!=siz(b));
  // debug(a, b);
  int p=0;
  while(!b[p]) ++p;
  int inv=power(b[p], mod-2);
  poly c(siz(a)-siz(b)+1);
  rep(i, 0, siz(c)-1){
    c[i]=1ll*a[i+p]*inv%mod;
    rep(j, 0, siz(b)-1) a[i+j]=(a[i+j]-1ll*c[i]*b[j])%mod;
  }
  // debug(c);
  return c;
}

int n, dep[N], ans, inv[N], siz[N];
vector<int> G[N];
poly f[N];

void dfs(int u){
  siz[u]=1;
  if(G[u].empty()){
    f[u]={0, 1};
    return;
  }
  int mx=1;
  for(auto v:G[u]){
    G[v].erase(find(G[v].begin(), G[v].end(), u));
    dep[v]=dep[u]+1;
    dfs(v);
    siz[u]+=siz[v];
    mx=max(mx, siz(f[v])+1);
  }
  f[u]=poly(mx, 0);
  poly s{1};
  for(auto v:G[u]) s=s*f[v];
  for(auto v:G[u]){
    poly g=s/f[v];
    // debug(u, v, f[v], g);
    rep(i, 1, siz(f[v])-1) rep(j, 0, siz(g)-1) if(f[v][i] && g[j]){
      int p=1ll*f[v][i]*g[j]%mod*i%mod*inv[i+j]%mod; // choose i
      f[u][i+1]=(f[u][i+1]+p)%mod;
      ans=(ans+1ll*p*siz[v])%mod;
    }
  }
  // debug(u, f[u]);
}

void run(){
  rep(i, 1, n) G[i].clear(), ans=0;
  cin>>n;
  inv[1]=1;
  rep(i, 2, n) inv[i]=mod-1ll*mod/i*inv[mod%i]%mod;
  rep(i, 2, n){
    int u, v;
    cin>>u>>v;
    G[u].emplace_back(v);
    G[v].emplace_back(u);
  }
  dfs(1);
  long long sum=0;
  rep(i, 1, n) sum+=dep[i];
  sum-=ans;
  if(sum<0) sum+=mod;
  cout<<sum<<'\n';
}

signed main(){
  file("recollector");
  cin.tie(0)->sync_with_stdio(0);
  int c, t;
  cin>>c>>t;
  while(t--) run();
  cerr<<1.0*clock()/CLOCKS_PER_SEC<<endl;
}