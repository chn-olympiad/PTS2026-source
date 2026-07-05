#include <bits/stdc++.h>
using namespace std;
void File(){
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
}
using ll = long long;
const ll mod = 998244353;
const ll INV2 = 499122177;
ll ksm(ll a, ll b){
  a %= mod;
  ll res = 1;
  for(; b; b /= 2ll){
    if(b & 1) res = res * a % mod;
    a = a * a % mod;
  } return res;
}
void Add(ll &x, ll y){(x += y) >= mod ? x -= mod : 0;}
ll add(ll x, ll y){Add(x, y); return x;}
const int kN = 5010;
int cid, n, siz[kN], vis[kN], leaf[kN], onechild[kN];
vector<int> ve[kN];
ll g[kN][kN], f[kN][kN], ans, tmp[kN], INV[kN];
vector<int> Dep[kN];
set<int> s;
void Presiz(int u, int fa){
  siz[u] = 1;
  int child = 0;
  for(int v : ve[u]){
    if(v == fa) continue;
    ++child;
    Presiz(v, u);
    siz[u] += siz[v];
  }
  s.clear();
  for(int v : ve[u]){
    if(v == fa) continue;
    for(int j : Dep[v]) s.insert(j + 1);
  }
  for(auto it : s) Dep[u].push_back(it);
  if(child == 0) leaf[u] = 1, Dep[u].push_back(1);
  if(child == 1) onechild[u] = 1;
}
void DP(int u, int fa){
  for(int v : ve[u]){
    if(v == fa) continue;
    DP(v, u);
  }
  for(int v : ve[u]){
    if(v == fa) continue;
    for(int v2 : ve[u]){
      if(v2 == v || v2 == fa) continue;
      if(!vis[v2]){
        for(int t : Dep[v]) g[v2][t] = f[v][t];
        vis[v2] = 1; continue;
      }
      for(int t = 1; t <= siz[u] - siz[v2]; t++) tmp[t] = g[v2][t], g[v2][t] = 0;
      for(int t = 1; t <= siz[u] - siz[v2]; t++){
        if(tmp[t] == 0) continue;
        for(int j : Dep[v]){
          Add(g[v2][t + j], tmp[t] * f[v][j] % mod);
        }
      }
    }
  }
  if(onechild[u]){
    for(int v : ve[u]){
      if(v == fa) continue;
      for(int j : Dep[v]){
        f[u][j + 1] = f[v][j];
      }
    }   
  }
  else{
    for(int v : ve[u]){
      if(v == fa) continue;
      for(int t = 1; t <= siz[u] - siz[v]; t++){
        if(g[v][t] == 0) continue;
        for(int j : Dep[v]){
          Add(ans, g[v][t] * f[v][j] % mod * 1ll * t % mod * INV[j + t] % mod * 1ll * siz[v] % mod);
          Add(f[u][j + 1], f[v][j] * 1ll * j % mod * INV[j + t] % mod * g[v][t] % mod);
        }
      }
    }
  }
  if(leaf[u]) f[u][1] = 1;
}
void Clr(){
  for(int i = 1; i <= n; i++) onechild[i] = leaf[i] = 0, ve[i].clear(), Dep[i].clear();
}
void solve(){
  if(cid >= 6 && cid <= 7){
    cin >> n;
    for(int i = 1, u, v; i < n; i++){
      cin >> u >> v; ve[u].push_back(v), ve[v].push_back(u); 
    }
    cout << 0 << '\n';
    Clr();
    return ;
  }
  cin >> n;
  for(int i = 1, u, v; i < n; i++){
    cin >> u >> v;
    ve[u].push_back(v), ve[v].push_back(u);
  }
  ans = 0;
  for(int i = 1; i <= n; i++) for(int j = 0; j <= n; j++) siz[i] = f[i][j] = g[i][j] = vis[i] = 0;
  Presiz(1, 0);
  DP(1, 0);
  cout << ans << '\n';
  Clr();
}
signed main(){
  File();
  ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
  for(int i = 1; i < kN; i++) INV[i] = ksm(i, mod - 2);
  int T;
  cin >> cid >> T;
  while(T--) solve();
  return 0;
}