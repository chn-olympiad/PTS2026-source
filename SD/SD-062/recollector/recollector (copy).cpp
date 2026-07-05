#include<bits/stdc++.h>
#define fo(i,a,b) for(int i=(a);i<=(b);i++)
#define of(i,a,b) for(int i=(a);i>=(b);i--)
using namespace std;
constexpr int Mod = 998244353, N = 5005;
using ll = long long;
ll Inv[N], n, f[N][N], g[N], h[N], tmp[N], sz[N];
vector<int> G[N];
inline ll qpow(ll a, ll b) {
  ll r = 1;
  for(; b; b >>= 1, a = a * a % Mod)
    if(b & 1) r = r * a % Mod;
  return r;
}
inline ll inv(ll x) {
  if(x <= n)  return Inv[x];
  return qpow(x, Mod - 2);
}
template<class Tx,class Ty>
inline void add(Tx &x, Ty y) {
  x += y;
  if(x >= M)  x -= M;
}
void dfs(int u, int fa) {
  f[u][1] = 1, sz[u] = 1;
  fo(i, 1, n) g[i] = 1;
  for(int v : G[u])
    if(v != fa) {
      dfs(v, u);
      of(i, sz[u] + sz[v], 1) {
        h[i] = 0;
        fo(j, 1, min<int>(i, sz[v]))
          add(h[i], )

      }

      sz[u] += sz[v];

    }
}
void work() {
  cin >> n;
  fo(i, 1, n - 1) {
    int u, v;
    cin >> u >> v;
    G[u].push_back(v);
    G[v].push_back(u);
  }
  dfs(1, 0);
  fo(i, 1, n) G[i].clear();
}
int main() {
  ios::sync_with_stdio(0);
  cin.tie(nullptr);
  int c, t;
  cin >> c >> t;
  while(t--)  work();
  return 0;
}
