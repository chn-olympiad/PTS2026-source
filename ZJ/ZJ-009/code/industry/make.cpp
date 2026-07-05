#include<bits/stdc++.h>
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
mt19937 rnd(chrono::system_clock::now().time_since_epoch().count());
int ri(int l, int r){return rnd()%(r-l+1)+l;}

signed main(){
  cin.tie(0)->sync_with_stdio(0);
  int c=3, n=100;
  cout<<c<<' '<<n<<'\n';
  rep(i, 2, n) cout<<ri(1, i-1)<<' '<<i<<'\n';
  int m=1000;
  cout<<m<<'\n';
  rep(i, 1, m) cout<<ri(1, n)<<' '<<ri(1, n)<<' '<<0<<' '<<0<<' '<<2<<'\n';
}