#include <bits/stdc++.h>
#define ll long long
using namespace std;
const ll kM = 1e5 +5;
ll c, n, q, dis[kM], f[20][kM];
ll cur, ed[kM], ne[kM << 1], to[kM << 1];
void add(ll u, ll v){
  ne[++cur] = ed[u], ed[u] = cur, to[cur] = v;
  return;
}
void dfs(ll rt, ll fa){
  dis[rt] = dis[fa] + 1, f[0][rt] = fa;
  for(int i = 1; i <= 18; f[i][rt] = f[i - 1][f[i - 1][rt]], i++);
  for(int i = ed[rt]; i; i = ne[i]){
    if(to[i] != fa){
      dfs(to[i], rt);
    }
  }
  return;
}
ll lca(ll x, ll y){
  if(dis[x] < dis[y]) swap(x, y);
  for(int i = 18; ~i; i--){
    if(dis[f[i][x]] >= dis[y]) x = f[i][x];
  }
  if(x == y) return x;
  for(int i = 18; ~i; i--){
    if(f[i][x] != f[i][y]) x = f[i][x], y = f[i][y];
  }
  return f[0][x];
}
int main(){
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
  cin >> c >> n;
  for(int i = 1, u, v; i < n; i++){
    cin >> u >> v;
    add(u, v), add(v, u);
  }
  dfs(1, 1);
  if(c == 2){
    cin >> q;
    ll s, t, ox, oy, r;
    while(q--){
      cin >> s >> t >> ox >> oy >> r;
      ll ans = 0;
      if(ox == 0){
        if(oy == 0) ans = (s == t);
        else ans = 1;
      } else{
        if(oy == 0) ans = 1;
        else ans = dis[s] + dis[t] - 2 * dis[lca(s, t)] + 1;
      }
      cout << ans << "\n";
    }
    return 0;
  }
  return 0;
}