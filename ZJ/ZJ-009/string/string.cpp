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
using ll=unsigned long long;
const int N=203, M=3e7+3, mod=(1<<24)-1;
int n, K, a[N], fa[N], cnt;
pair<int, bool> lst[M];
tuple<int, int, int, bool> tr[N][2];

ll hsh(const int &k, const int &i, const int &c, const bool &f){
  ll s=0;
  s=k, s=s*(n+1)+i, s=s*(K+1)+c, s=s*2+f+1;
  return s;
}

ll B[mod+1];

int getid(ll x){
  x^=x<<3, x^=x>>7, x^=x<<13, x^=x<<17;
  return x&mod;
}

void run(){
  memset(B, 0, sizeof B);
  cin>>n>>K;
  rep(i, 1, n){
    char c; cin>>c;
    a[i]=c-'0';
  }
  for(int i=2, j=0; i<=n; i++){
    while(j && a[j+1]!=a[i]) j=fa[j];
    if(a[j+1]==a[i]) ++j;
    fa[i]=j;
  }
  rep(i, 0, n) rep(ch, 0, 1){
    vector<int> p{0};
    int j=i;
    for(; j; j=fa[j]) p.emplace_back(j);
    int d_k=0, d_c=0, n_i=0; bool d_f=0;
    for(auto j:p){
      if(a[j+1]==ch){
        if(j+1==n) d_f=1;
        else n_i=max(n_i, j+1), ++d_k;
      } else{
        if(a[j+1]>ch) ++d_c, ++d_k;
      }
    }
    tr[i][ch]=make_tuple(d_k, d_c, n_i, d_f);
  }
  queue<tuple<int, int, int, int, bool>> q;
  tuple<int, int, int, bool> I(0, 0, 0, 0);
  q.emplace(1, 0, 0, 0, 0);
  B[getid(hsh(0, 0, 0, 0))]=hsh(0, 0, 0, 0);
  cnt=1;
  while(!q.empty()){
    auto [u, k, i, c, f]=q.front(); q.pop();
    if(k==K && f){
      vector<int> ans;
      for(; u!=1; u=lst[u].first) ans.emplace_back(lst[u].second);
      reverse(ans.begin(), ans.end());
      for(auto x:ans) cout<<x;
      cout<<'\n';
      return;
    }
    for(bool ch:{0, 1}){
      auto [d_k, d_c, n_i, d_f]=tr[i][ch];
      int nk=k+d_k+c, ni=n_i, nc=c+d_c, nf=f||d_f;
      if(nk>K) continue;

      ll val=hsh(nk, ni, nc, nf);

      int p=getid(val);
      while(B[p] && B[p]!=val) ++p, p&=mod;
      if(!B[p]){
        int v=++cnt;
        lst[v]=make_pair(u, ch);
        B[p]=val;
        q.emplace(v, nk, ni, nc, nf);
      }
    }
  }
  cout<<"Impossible\n";
}

signed main(){
  file("string");
  cin.tie(0)->sync_with_stdio(0);
  int c, t; cin>>c>>t;
  while(t--) run();
  cerr<<1.0*clock()/CLOCKS_PER_SEC<<endl;
} 