#include<bits/stdc++.h>
#define ll long long
#define pb emplace_back
using namespace std;

const int N = 5000 + 5, M = 2e5 + 10;
const ll mod = 998244353;

inline void chkmax(int& x, int y){if(x < y) x = y;}
inline void chkmin(int& x, int y){if(x > y) x = y;}
inline void chkmax(ll& x, ll y){if(x < y) x = y;}
inline void chkmin(ll& x, ll y){if(x > y) x = y;}
inline void ADD(ll& x, ll y){x += y; (x >= mod) ? (x -= mod) : 0ll;}
inline void MUL(ll& x, ll y){x = x * y % mod;}

inline ll qpow(ll x, int y){
  ll ret = 1;
  for(; y; y >>= 1, x = x * x % mod) if(y & 1) ret = ret * x % mod;
  return ret;
}

int n, siz[N];
ll inv[N], f[N][N], pre[N][N], dep[N], ans, suf[N][N], up[N], us[N], G[N][N];
vector<int> vec[N];

void dfs(int u, int fa){
  bool lf = 1; siz[u] = 1;int m = vec[u].size() - 1;
  int gh = 0;
  for(int i = 1; i <= m; i++){
    int v = vec[u][i]; if(v == fa){gh = i; continue;}
    lf = 0; dfs(v, u); siz[u] += siz[v];
  } 
  if(gh){
    for(int i = gh + 1; i <= m; i++) vec[u][i - 1] = vec[u][i];
    m--;
  }
  if(lf) return (f[u][1] = 1), (dep[u] = 1), void();
  pre[0][0] = 1; us[m + 1] = 0;
  for(int i = 1; i <= m; i++){
    int v = vec[u][i]; if(v == fa) continue;
    for(int lv = 1; lv <= dep[v]; lv++) for(int lu = 0; lu <= dep[u]; lu++) ADD(pre[i][lu + lv], pre[i - 1][lu] * f[v][lv] % mod);
    dep[u] += dep[v]; up[i] = dep[u];
  } 
  suf[m + 1][0] = 1; dep[u] = 0;
  for(int i = m; i; i--){
    int v = vec[u][i]; if(v == fa) continue;
    for(int lv = 1; lv <= dep[v]; lv++) for(int lu = 0; lu <= dep[u]; lu++) ADD(suf[i][lu + lv], suf[i + 1][lu] * f[v][lv] % mod);
    dep[u] += dep[v]; us[i] = dep[u];
  }
  for(int i = 1; i <= m; i++){
    int v = vec[u][i]; if(v == fa) continue;
    for(int L = 0; L <= up[i - 1]; L++) for(int R = 0; R <= us[i + 1]; R++) ADD(G[v][L + R], pre[i - 1][L] * suf[i + 1][R] % mod);
    for(int lenv = 0; lenv <= dep[v]; lenv++){
      ll sum = 0;
      for(int lenu = 0; lenu <= dep[u] - dep[v]; lenu++) ADD(sum, G[v][lenu] * inv[lenu + lenv] % mod);
      sum = sum * f[v][lenv] % mod * lenv % mod; 
      ADD(ans, sum * siz[v] % mod); ADD(f[u][lenv + 1], sum);
    }
  } 
  dep[u]++;
  for(int i = 0; i <= m + 1; i++) for(int j = 0; j <= dep[u]; j++) pre[i][j] = us[i] = suf[i][j] = up[i] = 0;
}

void solve(){
  cin >> n;
  for(int i = 1; i <= n; i++) vec[i].pb(0);
  for(int i = 1; i < n; i++){
    int x, y; cin >> x >> y;
    vec[x].pb(y); vec[y].pb(x);
  } dfs(1, 0);
  ans = mod - ans;
  for(int i = 2; i <= n; i++) ADD(ans, siz[i]);
  cout << ans << "\n";
}
void clr(){
  ans = 0;
  for(int u = 1; u <= n; u++){
    vec[u].clear();
    for(int i = 0; i <= n; i++) G[u][i] = f[u][i] = 0;
    dep[u] = 0;
  }
}

signed main(){
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  inv[0] = inv[1] = 1;
  for(int i = 2; i < N; i++) inv[i] = mod - (mod / i) * inv[mod % i] % mod;//, cerr << i * inv[i] % mod << "\n";
  ios::sync_with_stdio(0);
  cin.tie(0); cout.tie(0);
  int c; int T = 1; cin >> c >> T; while(T--) solve(), clr();

  return 0;
}
