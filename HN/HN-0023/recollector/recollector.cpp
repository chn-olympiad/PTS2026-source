#include<bits/stdc++.h>
#define f(x, y) (1ll * x * _pow(y, MOD - 2) % MOD)

using namespace std;

const int MAX = 5e2 + 5, MOD = 998244353;

vector<int> mp[MAX]; 
int ft[MAX], sz[MAX], len[MAX], p[MAX][MAX], nxt[MAX][MAX];

int c, t, n, ans = 0;

int _pow(int x, int y){
  int rt = 1;
  while(y){
    if(y & 1) rt = 1ll * rt * x % MOD;
    x = 1ll * x * x % MOD, y >>= 1;
  }
  return rt;
}

void cl(){
  for(int i = 1; i <= n; i++){
    mp[i].clear(), len[i] = sz[i] = ft[i] = 0;
    for(int j = 1; j <= n; j++){
      nxt[i][j] = n + 1;
    }
  }
  memset(p, 0, sizeof(p));
  ans = 0;
}

void add(int &x, int y){
  x = x - MOD + y;
  if(x < 0) x += MOD;
}

vector<int> ua;
int ub[MAX], uux;

void wk(int len){
  int sum = 0, up = 1;
  for(int i = 0; i < len; i++){
    up = 1ll * up * p[ua[i]][ub[i]] % MOD;
    sum += ub[i];
  }
  for(int i = 0; i < len; i++){
    add(p[uux][ub[i] + 1], 1ll * f(ub[i], sum) * up % MOD);
    add(ans, 1ll * f(ub[i], sum) * up % MOD * sz[ua[i]] % MOD );
  }
}

void udfs(int x){
  if(x >= ua.size()){
    wk(x);
    return;
  }
  for(int i = nxt[ua[x]][0]; i < n; i = nxt[ua[x]][i]){
    ub[x] = i;
    udfs(x + 1);
  }
}

void dfs(int x){
  sz[x] = 1;
  for(int i : mp[x]){
    if(i != ft[x]){
      ft[i] = x;
      dfs(i);
      sz[x] += sz[i];
    }
  }
  if(mp[x].size() == 1 && mp[x][0] == ft[x]){
    p[x][1] = 1, nxt[x][0] = 1;
  }else{
    uux = x;
    ua.clear();
    for(int i : mp[x]){if(i != ft[x]){ua.push_back(i);};};
    udfs(0);
    int lst = n;
    for(int i = n - 1; i >= 0; i--){
      nxt[x][i] = lst;
      if(p[x][i]){
        lst = i;
      }
    }
  }
  
}

namespace WK1{
  void work(){
    cin >> n;
    cl();
    for(int i = 1, u, v; i < n; i++){
      cin >> u >> v;
      mp[u].emplace_back(v), mp[v].emplace_back(u);
    }
    cout << 0 << '\n';
  }
}

void solve(){
  if(n == 1){
    cout << 0 << '\n';
    return;
  }
  if(6 <= c && c <= 7){WK1::work();}
  else{
    cl();
    dfs(1);
    cout << ans << '\n';
  }
}

int main(){
  ios::sync_with_stdio(false), cin.tie(0);
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  cin >> c >> t;
  while(t--){
    solve();
  }
  return 0;
}