#include<bits/stdc++.h>
using namespace std;
int C, T;
#define int long long

const int N=5010, mod=998'244'353;
int n, m, p, ans, inv[N], d[N], fa[N], so[N], l[N], s[N], c[N];
vector<int> g[N], e[N], tmp;
vector<vector<int>> r;

int ksm(int x, int y, int m) { int r=1; for(; y; x=x*x%m, y>>=1) if(y&1) r=r*x%m; return r; }
void dfs(int u) { m=max(m, d[u]=d[fa[u]]+1), e[d[u]].emplace_back(u); for(int v: g[u]) if(v!=fa[u]) fa[v]=u, dfs(v); }
void push(int u, int k) { c[u]=(c[u]+p*k)%mod; for(int v: g[u]) if(v!=fa[u]) push(v, k+(so[u]!=v)); }
void calc() { for(int u=1; u<=n; u++) l[u]=s[u]=0; for(int d=m; d; d--) for(int u: e[d]) s[fa[u]]+=(l[u]=l[so[u]]+1); p=1; for(int u=1; u<=n; u++) if(so[u]) p=p*l[so[u]]%mod*inv[s[u]]%mod; push(1, 0); }
void res(int x) { if(x==r.size()) return calc(); for(int u: r[x]) so[fa[u]]=u, res(x+1), so[fa[u]]=0; }

void Um_nik() {
  cin>> n, m=ans=0;
  for(int u=1; u<=n; u++) {
    d[u]=fa[u]=so[u]=l[u]=c[u]=0;
    g[u].clear(), e[u].clear();
  }
  for(int i=1, u, v; i<n; i++) {
    cin>> u>> v;
    g[u].emplace_back(v);
    g[v].emplace_back(u);
  }
  dfs(1), r.clear();
  for(int u=1; u<=n; u++) {
    tmp.clear();
    for(int v: g[u]) if(v!=fa[u]) tmp.emplace_back(v);
    if(tmp.size()) r.emplace_back(tmp);
  }
  res(0);
  for(int u=1; u<=n; u++) ans=(ans+c[u])%mod;
  cout<< ans<< '\n';
}

signed main() {
  cin.tie(nullptr)->sync_with_stdio(0);
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  for(int i=1; i<N; i++) inv[i]=ksm(i, mod-2, mod);
  for(cin>> C>> T; T--; ) Um_nik();
  return 0;
}
// 10:41 28pts