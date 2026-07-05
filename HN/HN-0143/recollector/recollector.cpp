#include <bits/stdc++.h>
#define ll long long
using namespace std;
const ll kM = 5005, mod = 998244353;
ll c, q, n, u, v, sz[kM];
ll cur, ed[kM], ne[kM << 1], to[kM << 1];
ll g[kM], p[kM][kM], f[kM];
void add(ll u, ll v){
  ne[++cur] = ed[u], ed[u] = cur, to[cur] = v;
  return;
}
ll qpow(ll a, ll b){
  ll ret = 1;
  while(b){
    if(b & 1) ret = ret * a % mod;
    a = a * a % mod, b >>= 1; 
  }
  return ret;
}
void dfs(ll rt, ll fa){
  sz[rt] = g[rt] = 1;
  ll ss = 0;
  for(int i = ed[rt]; i; i = ne[i]){
    if(to[i] != fa){
      dfs(to[i], rt);
      sz[rt] += sz[to[i]];
      ss = (ss + f[to[i]]) % mod;
    }
  }
  for(int j = 0; j <= n + 1; j++){
    p[rt][j] = 0;
  }
  if(sz[rt] == 1) p[rt][1] = 1;
  for(int i = ed[rt]; i; i = ne[i]){
    if(to[i] != fa){
      for(int j = 1; j <= n + 1; j++){
        ll tt = (((j - 1) + ss - f[to[i]]) % mod + mod) % mod;
        ll tmp = p[to[i]][j - 1] * (j - 1) % mod * qpow(tt, mod - 2) % mod;
        p[rt][j] = (p[rt][j] + tmp) % mod;
        g[to[i]] -= tmp;
        g[to[i]] = (g[to[i]] % mod + mod) % mod;
      }
    }
  }
  f[rt] = 0;
  for(int i = 0; i <= n + 1; i++){
    f[rt] += i * p[rt][i] % mod;
    f[rt] %= mod;
  }
  return;
}
int main(){
  ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  cin >> c >> q;
  while(q--){
    cin >> n;
    for(int i = 1; i < n; i++){
      cin >> u >> v;
      add(u, v), add(v, u);
    }
    dfs(1, 0);
    ll ans = 0;
    for(int i = 2; i <= n; i++){
      ans = (ans + g[i] * sz[i] % mod) % mod;
    }
    cout << ans << "\n";
    cur = 0;
    for(int i = 1; i<= n; ed[i] = 0, i++);
  }
  return 0;
}