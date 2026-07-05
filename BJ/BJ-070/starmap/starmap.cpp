#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
#define IL inline
const int N = 505;
int C;
void init(int c, int t) { C = c; }
struct Sol3 {
  struct node {
    int a, b, c, x;
    bool operator < (const node& o) const {
      return x == o.x ? (a == o.a ? (b == o.b ? c < o.c : b < o.b) : a < o.a) : x > o.x;
    }
    bool operator == (const node& o) const {
      return o.a == a && o.b == b && o.c == c && o.x == x;
    }
  };
  struct Set {
    priority_queue<node> q, del;
    IL void ins(node x) { q.push(x); }
    IL int sz() { return (int)q.size() - (int)del.size(); }
    IL node tp() { while (del.size() && q.top() == del.top()) q.pop(), del.pop(); return q.top(); }
    IL void ers(node x) { del.push(x); }
    IL void cls() { while (q.size()) q.pop(); while (del.size()) del.pop(); }
  } s;
  struct info {
    int a, b, c;
  };
  bool g[N][N];
  IL int cal(int a, int b, int c) {
    return g[a][b] + g[a][c] + g[b][c];
  }
  vector<info> v;
  IL void t(int a, int b, int c) {
    if (a > b) swap(a, b);
    if (a > c) swap(a, c);
    if (b > c) swap(b, c);
    v.push_back({a, b, c});
    s.ers({a, b, c, cal(a, b, c)});
  }
  void solve(int n, int m, int k, int p, vector<int> U, vector<int> V) {
    vector<info>op;
    for (int i = 1; i <= n; ++i)
      for (int j = 1; j <= n; ++j)
        g[i][j] = 0;
    for (int i = 0; i < m; ++i)
      g[min(U[i], V[i])][max(U[i], V[i])] = 1;
    s.cls();
    for (int a = 1; a <= n; ++a)
      for (int b = a + 1; b <= n; ++b)
        for (int c = b + 1; c <= n; ++c)
          s.ins({a, b, c, cal(a, b, c)});
    for (int cs = 0; cs < p; ++cs) {
      node u = s.tp();
      if (u.x >= 2) break;
      int a = u.a, b = u.b, c = u.c;
      op.push_back({a, b, c});
      s.ers({a, b, c, cal(a, b, c)});
      for (int _a = 1; _a <= n; ++_a) {
        if (_a != b && _a != c && _a != a) t(_a, b, c);
      }
      for (int _b = 1; _b <= n; ++_b) {
        if (_b != a && _b != c && _b != b) t(a, _b, c);
      }
      for (int _c = 1; _c <= n; ++_c) {
        if (_c != a && _c != b && _c != c) t(a, b, _c);
      }
      g[a][b] ^= 1, g[a][c] ^= 1, g[b][c] ^= 1;
      for (info z : v) {
        int p = z.a, q = z.b, r = z.c;
        s.ins({p, q, r, cal(p, q, r)});
      }
      v.clear();
    }
    int tot = 0;
    for (int i = 1; i <= n; ++i)
      for (int j = i + 1; j <= n; ++j)
        tot += g[i][j];
    report(tot);
    for (info x : op)
      invert({x.a, x.b, x.c});
  }
}s33;
struct SolA {
  bool g[N][N];
  struct node{
    vector<int> v;int x;
    bool operator<(const node&o)const{
      if(x!=o.x)return x<o.x;
      if(v.size()!=o.v.size())return v.size()<o.v.size();
      for(int i=0;i<v.size();++i)if(v[i]!=o.v[i])return v[i]<o.v[i];
    }
  };
  set<node> st;
  void bd(int n,int k){
    st.clear();
    for(int s=0;s<(1<<n);++s){
      if(__builtin_popcount(s)==k){
        vector<int> v;
        for(int i=0;i<n;++i)
        if(s>>i&1)v.push_back(i);
        int cnt=0;
        for(int i=0;i<v.size();++i)
        for(int j=i+1;j<v.size();++j)
        cnt+=g[v[i]][v[j]];
        st.insert({v,cnt});
      }
    }
  }
  void solve(int n,int m,int k,int p,vector<int>U,vector<int>V) {
    for(int i=0;i<n;++i)for(int j=0;j<n;++j)g[i][j]=0;
    for(int i=0;i<m;++i)g[min(U[i],V[i])-1][max(U[i],V[i])-1]=1;
    bd(n,k);
    int ans=0;
    vector<node> op;
    for(int cs=0;cs<p;++cs){
      if(!st.size())break;
      node u=*st.begin();
      if(u.x>=k*(k-1)/2-u.x)break;
      op.push_back(u);
      for(int i=0;i<k;++i)
        for(int j=i+1;j<k;++j)
          g[u.v[i]][u.v[j]]^=1;
      bd(n,k);
    }
    for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)ans+=g[i][j];
    report(ans);
    for(node x:op){vector<int> v=x.v;for(int &y:v)++y;invert(v);}
  }
} A;
struct RND{
  int d[N], mx[N];
  bool f[N][N];
  void solve(int n,int m,int k,int p,vector<int>U,vector<int>V){
  for (int i = 0; i < n; ++i)
    for (int j = 0; j < n; ++j)
      f[i][j] = 0;
  for (int i = 0; i < n; ++i)
    f[i][i] = 1, mx[i] = i;
  for (int i = 0; i < n; ++i)
    for (int j = max(0, k - n + i); j <= min(k - 1, i); ++j)
      assert(0 <= i + (k - 1 - 2 * j) && i + (k - 1 - 2 * j) < n), f[i][i + (k - 1 - 2 * j)] = 1;
  for (int p = 0; p < n; ++p)
    for (int i = 0; i < n; ++i)
      for (int j = 0; j < n; ++j)
        f[i][j] |= f[i][p] && f[p][j];
  for (int i = 0; i < n; ++i)
    for (int j = n - 1; ; --j)
      if (f[i][j]) { mx[i] = j; break; }
  for (int i = 1; i <= n; ++i)
    d[i] = 0;
  for (int i = 0; i < m; ++i)
    ++d[U[i]],++d[V[i]];
  int ans = 0;
  for (int i = 1; i <= n; ++i) {
    ans += mx[d[i]];
  }
  report(ans>>1);
}
}rnd;
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v){
  if(C<=2)A.solve(n,m,k,p,u,v);
  else if(5<=C&&C<=7)s33.solve(n,m,k,p,u,v);
  else  rnd.solve(n,m,k,p,u,v);
}