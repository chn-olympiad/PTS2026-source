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

map<pair<int, int>, int> mp;

int get(int l, int r){
  pair<int, int> x(l, r);
  if(mp.count(x)) return mp[x];
  else return mp[x]=query(l, r);
}

vector<int> perm(int n){
  mp.clear();
  if(typ==9 || typ==10){
    vector<int> a(n);
    int nw=1;
    rep(i, 1, n-1){
      int x=get(0, i);
      if(x>nw){
        a[i]=nw;
        nw=x;
      }
    }
    vector<int> d, vis(n);
    rep(i, 0, n-1) vis[a[i]]=1;
    rep(i, 0, n-1) if(!vis[i]) d.emplace_back(i);
    per(i, n-1, 1) if(!a[i]){
      a[i]=d.back();
      d.pop_back();
    }
    // debug(a);
    return a;
  }
  int l=0, r=n-1;
  while(l<r){
    int mid=l+r>>1;
    if(get(0, mid)) r=mid;
    else l=mid+1;
  }
  if(typ==11 || typ==12){
    vector<int> a(n);
    int pl=l, pr=l, nw=1;
    while(pl>0 || pr<n-1){
      if(pl>0 && get(pl-1, pr)>nw) a[--pl]=nw;
      else a[++pr]=nw;
      ++nw;
    } 
    return a;
  }
  if(typ==13 || typ==14){
    vector<int> a(n), vis(n);
    set<int> emp;
    rep(i, 0, n-1) emp.emplace(i);
    vis[0]=1, emp.erase(l);
    int pl=l, pr=l, nw=1;
    while(pl>0 || pr<n-1){
      int l=pl, r=pr;
      while(1){
        l=max(0, l-1), r=min(n-1, r+1);
        if(get(l, r)==nw) continue;
        int x=get(l, pr);
        if(x>nw){
          a[l]=nw, vis[nw]=1, ++nw, emp.erase(l);
          for(; nw<x; nw++) if(!vis[nw]){
            auto it=emp.lower_bound(l);
            a[*it]=nw, vis[nw]=1;
            emp.erase(it);
          }
          pl=l;
          break;
        }
        x=get(pl, r);
        if(x>nw){
          a[r]=nw, vis[nw]=1, ++nw, emp.erase(r);
          for(; nw<x; nw++) if(!vis[nw]){
            auto it=emp.lower_bound(pl);
            a[*it]=nw, vis[nw]=1;
            emp.erase(it);
          }
          pr=r;
          break;
        }
      }
    }
    return a;
  }
  vector<int> a(n), vis(n);
  set<int> emp;
  rep(i, 0, n-1) emp.emplace(i);
  vis[0]=1, emp.erase(l);
  int pl=l, pr=l, nw=1;
  while(pl>0 || pr<n-1){
    int l=pl, r=pr;
    while(1){
      l=max(0, l-1), r=min(n-1, r+1);
      int x=get(l, pr);
      if(x>nw){
        a[l]=nw, vis[nw]=1, ++nw, emp.erase(l);
        for(; nw<x; nw++) if(!vis[nw]){
          auto it=emp.lower_bound(l);
          a[*it]=nw, vis[nw]=1;
          emp.erase(it);
        }
        pl=l;
        break;
      }
      x=get(pl, r);
      if(x>nw){
        a[r]=nw, vis[nw]=1, ++nw, emp.erase(r);
        for(; nw<x; nw++) if(!vis[nw]){
          auto it=emp.lower_bound(pl);
          a[*it]=nw, vis[nw]=1;
          emp.erase(it);
        }
        pr=r;
        break;
      }
    }
  }
  return a;
}