#include"perm.h"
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

int typ;

void init(int C, int T){typ=C;}

int get(int l, int r){
  if(l>r) return 0;
  else return query(l, r);
}

vector<int> perm(int n){
  int pos=-1;
  vector<int> a(n, -1);
  int lst=n;
  rep(i, 0, n-1){
    int x=get(i+1, n-1);
    if(x==lst) continue;
    if(x==0){pos=i, a[pos]=0; break;}
    a[i]=x, lst=x;
  }
  lst=n;
  per(i, n-1, pos+1){
    int x=get(0, i-1);
    if(x==lst) continue;
    a[i]=x, lst=x;
  }
  vector<int> p(n, -1);
  set<int> s;
  rep(i, 0, n-1) if(a[i]!=-1) p[a[i]]=i; else s.emplace(i);
  int l=n, r=0;
  rep(i, 0, n-1){
    if(p[i]==-1){
      auto it=s.lower_bound(l);
      a[*it]=i, p[i]=*it;
      s.erase(it);
    } else{
      l=min(l, p[i]);
      r=max(r, p[i]);
    }
  }
  return a;
}