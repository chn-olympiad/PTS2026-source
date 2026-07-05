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
const int N=255;
int typ, n, m, a[N], b[N], c[N], s[N];
bool f[N][N];
bool bit(int s, int k){return s>>k&1;}

void run(){
  cin>>n>>m;
  rep(i, 1, n) cin>>a[i];
  rep(i, 1, m) cin>>b[i];
  if(m==1){
    int x=0;
    rep(i, 1, n) x^=a[i];
    if(x==b[1]){
      cout<<"Yes\n";
      rep(i, 2, n) cout<<"1 ";
      cout<<'\n';
    } else{
      cout<<"No\n";
    }
    return;
  }
  if(n<=16 && m<=16){
    rep(s, 0, (1<<n-m)-1){
      deque<int> q;
      rep(i, 1, n) q.emplace_back(a[i]);
      rep(i, 0, n-m-1) 
        if(!bit(s, i)){
          int x=q.front(); q.pop_front();
          int y=q.front(); q.pop_front();
          q.emplace_back(x^y);
        } else{
          int x=q.back(); q.pop_back();
          int y=q.back(); q.pop_back();
          q.emplace_front(x^y);
        }
      rep(i, 1, m) c[i]=q.front(), q.pop_front();
      bool flag=1;
      rep(i, 1, m) if(c[i]!=b[i]){flag=0; break;}
      if(flag){
        cout<<"Yes\n";
        rep(i, 0, n-m-1) cout<<bit(s, i)+1<<' ';
        cout<<'\n';
        return;
      }
    }
    cout<<"No\n";
    return;
  }
}

signed main(){
  // file("night");
  cin.tie(0)->sync_with_stdio(0);
  int t;
  cin>>typ>>t;
  while(t--) run();
}