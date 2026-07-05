#include<bits/stdc++.h>
using namespace std;

const int N=100'010, M=22;
int C, n, m, x, dg[N];
vector<int> g[N];

int idx, dfn[N], dep[N], f[N][M];
int calc(int u, int v) { return dfn[u]<dfn[v]? u: v; }
void dfs(int u, int fa) { dep[u]=dep[fa]+1, f[dfn[u]=++idx][0]=fa; for(int v: g[u]) if(v!=fa) dfs(v, u); }
void init() { for(int j=1; (1<<j)<=n; j++) for(int i=1; i+(1<<j)-1<=n; i++) f[i][j]=calc(f[i][j-1], f[i+(1<<j-1)][j-1]); }
int lca(int u, int v, int l=0) { if(u==v) return u; if((u=dfn[u])>(v=dfn[v])) swap(u, v); return l=__lg(v-u++), calc(f[u][l], f[v-(1<<l)+1][l]); }

int main() {
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
  cin.tie(nullptr)->sync_with_stdio(0);
  cin>> C>> n;
  for(int i=1, u, v; i<n; i++) {
    cin>> u>> v;
    g[u].emplace_back(v), dg[u]++;
    g[v].emplace_back(u), dg[v]++;
  }
  if(C==1) {
    for(int i=1; i<=n; i++) if(dg[i]==n-1) x=i;
    for(cin>> m; m--; ) {
      int s, t, p, q, r;
      cin>> s>> t>> p>> q>> r;
      if(s==t) { cout<< 1<< '\n'; continue; }
      if(s==x||t==x) {
        if(p+q==0) {
          if(r==1) cout<< 0<< '\n';
          else cout<< 1<< '\n';
        } else if(p+q==1) {
          if(r==1) cout<< 1<< '\n';
          else cout<< 2<< '\n';
        } else {
          if(r==1) cout<< 2<< '\n';
          else cout<< 4<< '\n';
        }
      } else {
        if(p+q==0) {
          if(r<=2) cout<< 0<< '\n';
          else cout<< 1<< '\n';
        } else if(p+q==1) {
          if(r<=2) cout<< r<< '\n';
          else cout<< 3<< '\n';
        } else {
          if(r==1) cout<< 3<< '\n';
          else if(r==2) cout<< 7<< '\n';
          else cout<< 9<< '\n';
        }
      }
    }
  } else if(C==2) {
    for(dfs(1, 0), init(), cin>> m; m--; ) {
      int s, t, p, q, r, l;
      cin>> s>> t>> p>> q>> r, l=lca(s, t);
      if(s==t) { cout<< 1<< '\n'; continue; }
      if(p+q==0) cout<< 0<< '\n';
      else if(p+q==1) cout<< 1<< '\n';
      else cout<< dep[s]+dep[t]-2*dep[l]+1<< '\n';
    }
  }
  return 0;
}