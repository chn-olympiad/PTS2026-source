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
int typ, n, m, a[N], b[N], c[N], s[N], f[N][N];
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
  bool flag=1;
  rep(i, 1, n){
    if(i<=3) flag=flag&&(a[i]==1);
    else flag=flag&&(a[i]%2==0);
  }
  rep(i, 1, m){
    if(i<=3) flag=flag&&(b[i]==1);
    else flag=flag&&(b[i]%2==0);
  }
  if(flag){
    memset(f, -1, sizeof f);
    n-=3, m-=3;
    rep(i, 1, n) a[i]=a[i+3];
    rep(i, 1, n) b[i]=b[i+3];
    rep(i, 1, n) s[i]=s[i-1]^a[i];
    if(m==0){
      if(s[n]==0){
        cout<<"Yes\n";
        // rep(i, 1, n-m) cout<<"1 ";
        int pl=0, pr=n;
        rep(_, 1, n-m){
          if(pl>=2){
            cout<<"1 ";
            pl-=2;
          } else if(pr>=2){
            cout<<"2 ";
            pr-=2;
          } else{
            if(pl==1 && pr==1) cout<<"1 2 ";
            else if(pl==1 && pr==0) cout<<"1 ";
            else if(pr==1) cout<<"2 ";
          }
        }
        cout<<'\n';
      } else{
        cout<<"No\n";
      }
      return;
    }
    f[0][0]=0;
    //f(j, i) b_{1...j} pair a_{1...i}
    rep(j, 0, m-1) rep(i, j, n) if(f[j][i]!=-1){
      if(j==i) if(a[i+1]==b[j+1]) f[j+1][i+1]=i;
      for(int k=i+4; k<=n; k+=3) if(b[j+1]==(s[k]^s[i])) f[j+1][k]=i;
    }
    // rep(i, 1, n) cout<<a[i]<<" "; cout<<endl;
    // rep(i, 1, m) cout<<b[i]<<' '; cout<<endl;
    rep(i, 0, n) if(f[m][i]!=-1 && (s[n]^s[i])==0 && (n-i)%3==0){
      // debug(m, i, f[m][i], s[n], s[i]);
      vector<int> opt;
      auto print=[&](vector<int> d)->void {
        for(auto x:d) opt.emplace_back(x);
      };
      int c=(n-i)/3;
      cout<<"Yes\n";
      rep(i, 1, c) print({2, 1, 2});
      int x=m, y=i;
      vector<int> d;
      while(x<y){
        d.emplace_back(y-f[x][y]);
        y=f[x][y], --x;
      }
      int sum=0;
      for(auto x:d) sum+=x;
      // debug(d);
      for(auto len:d){
        print({2, 2});
        while(len>4){
          print({2, 1, 2});
          len-=3;
        }
      }
      for(auto len:d){
        print({1});
      }
      // debug(opt);
      for(auto x:opt) cout<<x<<' ';
      // assert(opt.size()==n-m);
      cout<<'\n';
      return;
    }
    cout<<"No\n";
  }
}

signed main(){
  file("night");
  cin.tie(0)->sync_with_stdio(0);
  int t;
  cin>>typ>>t;
  while(t--) run();
}