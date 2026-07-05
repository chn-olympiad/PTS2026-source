#include <bits/stdc++.h>

using namespace std;

const int MAXN = 5e3 + 10, P = 998244353;

int c, t, n;
long long ans, cnt, len[MAXN], l[MAXN], p[MAXN], s[MAXN];
vector<int> g[MAXN];
bool v[MAXN], ff;

int Ksm(int a, int b){
  // a = (a + P) % P;
  int ans = 1;
  while(b){
    if(b & 1) ans = 1ll * a * ans % P;
    a = 1ll * a * a % P, b >>= 1;
  }
  return ans;
}

void dfs(int x, int f){  
  if(!ff) return ;

  if(v[x]) s[x] = s[f];
  else s[x] = s[f] + 1;

  len[x] = 1;
  int c = 0, s = 0;
  for(int xx: g[x]){
    if(xx == f) continue;
    dfs(xx, x);
    if(v[xx]){
      if(v[x]) len[x] += len[xx]; // 所在重链长度
      c++;
    } 

    l[xx] = 1;
    for(int xxx: g[xx]){
      if(xxx == x) continue;
      if(v[xxx]) l[xx] = len[xxx] + 1;
    }
    s += l[xx];
  }
  for(int xx: g[x]){
    if(xx == f) continue;
    p[xx] = 1ll * l[xx] * Ksm(s, P - 2) % P;
  }
  if((!f || g[x].size() != 1) && c != 1) ff = 0;
}

int Check(){
  ff = 1;
  dfs(1, 0);
  if(!ff) return -1;
  
  p[1] = 1;
  long long ss = 0, pp = 1;

  for(int i = 2; i <= n; i++){
    if(v[i]) pp = pp * p[i] % P;
    ss = (ss + s[i]) % P;
  }
  return pp * ss % P;
}

void dfs(int x){
  if(x == n + 1){
    int s = Check();
    if(s != -1) ans = (ans + s) % P;
    return ;
  }
  v[x] = 1;
  dfs(x + 1);
  v[x] = 0;
  dfs(x + 1);
}

void Solve(){
  cin >> n;
  for(int i = 1, u, v; i < n; i++){
    cin >> u >> v;
    g[u].push_back(v);
    g[v].push_back(u);
  }

  if(c <= 5){
    v[1] = 1;
    dfs(2);
    cout << ans << '\n';
  } else {
    cout << 0 << '\n';
  }
  for(int i = 1; i <= n; i++){
    g[i].clear(), v[i] = 0, len[i] = l[i] = 0;
  }
  ans = 0;
}

int main(){
  ios::sync_with_stdio(0), cin.tie(0);
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);

  cin >> c >> t;
  while(t--){
    Solve();
  }
  return 0;
}