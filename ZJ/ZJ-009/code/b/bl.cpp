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
const int N=203;
int n, K, a[N], fa[N], CNT;
unordered_map<int, tuple<int, int, int, bool, bool>> mp[2][N][3003];
tuple<int, int, int, bool> tr[N][2];
//(delta_k, delta_c, nxt_i, delta_f)

void run(){
  rep(i, 0, 1) rep(j, 0, n) rep(k, 0, K) mp[i][j][k].clear();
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
  queue<tuple<int, int, int, bool>> q;
  tuple<int, int, int, bool> I(0, 0, 0, 0);
  mp[0][0][0][0]=make_tuple(0, 0, 0, false, false), q.emplace(I);
  CNT=0;
  while(!q.empty()){
    ++CNT;
    auto [k, i, c, f]=q.front(); q.pop();
    if(k==K && f){
      vector<int> ans;
      auto dfs=[&](auto &&sf, int k, int i, int c, int f)->void {
        if(k==0 && i==0 && c==0 && f==0) return;
        auto [_k, _i, _c, _f, _p]=mp[f][i][k][c];
        sf(sf, _k, _i, _c, _f);
        ans.emplace_back(_p);
      };
      dfs(dfs, k, i, c, f);
      for(auto x:ans) cout<<x;
      cout<<'\n';
      cerr<<CNT<<endl;
      return;
    }
    for(bool ch:{0, 1}){
      auto [d_k, d_c, n_i, d_f]=tr[i][ch];
      int nk=k+d_k+c, ni=n_i, nc=c+d_c, nf=f||d_f;
      if(nk>K) continue;
      if(!mp[nf][ni][nk].count(nc)){
        // debug(nk, ni, nf, nc);
        mp[nf][ni][nk][nc]=make_tuple(k, i, c, f, ch);
        q.emplace(make_tuple(nk, ni, nc, nf));
      }
    }
  }
  cout<<"Impossible\n";
}

signed main(){
  cin.tie(0)->sync_with_stdio(0);
  int c, t; cin>>c>>t;
  while(t--) run();
  cerr<<1.0*clock()/CLOCKS_PER_SEC<<endl;
} 