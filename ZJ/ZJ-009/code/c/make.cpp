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
mt19937_64 rnd(chrono::system_clock::now().time_since_epoch().count());
int ri(int l, int r){return uniform_int_distribution<int>(l, r)(rnd);}

signed main(){
  cin.tie(0)->sync_with_stdio(0);
  int c=0, t=5;
  cout<<c<<' '<<t<<'\n';
  while(t--){
    int n=150, k=2000;
    cout<<n<<' '<<k<<'\n';
    rep(i, 1, n) cout<<(ri(0, 100)<=20);
    cout<<'\n';
  }
}