#include<bits/stdc++.h>

#define int long long

using namespace std;

const int N = 5e3 + 10, MOD = 998244353;

int Pow(int x, int y){
  int res = 1;
  while(y){
    if(y & 1) (res *= x) %= MOD;
    (x *= x) %= MOD, y >>= 1;
  }
  return res;
}

int c, T, n, ans, s1, s2, s3, dp[N][N], vis[N], sz[N], dep[N];
vector<int> v[N];
set<int> s[N];

void dfss(int x, int fa, int s){
  int cnt = 0, op = 0, id = 0; (s1 += s) %= MOD;
  if(x != 1 && v[x].size() == 1){
    sz[x] = 1;
    return ;
  }
  for(int i : v[x]){
    if(i == fa) continue;
    dfss(i, x, s + !vis[i]), (op += sz[i]) %= MOD;
    if(vis[i]){
      cnt++, sz[x] = sz[i] + 1, id = i;
    }
  }
  if(cnt != 1) s2 = 0;
  else (s2 *= (sz[id] * Pow(op, MOD - 2) % MOD)) %= MOD;
}

void f(int p, int x, int i, int d){
  if(p == v[x].size()){
    (dp[x][d - dep[x] + 1] += s1 * (d - dep[x]) % MOD * Pow(s2, MOD - 2) % MOD) %= MOD;
  }
  if(v[x][p] == i){
    f(p + 1, x, i, d);
    return ;
  }
  int j = v[x][p];
  for(int k : s[j]){
    (s1 += dp[j][k - dep[x]] + sz[j]) %= MOD;
    s2 += k - dep[x];
    f(p + 1, x, i, d);
    (s1 += MOD - (dp[j][k - dep[x]] + sz[j]) % MOD) %= MOD;
    s2 -= k - dep[x];
  }
}

void dfs(int x, int fa, int d){
  sz[x] = 1, dep[x] = d;
  if(v[x].size() == 1){
    s[x].insert(d);
    return ;
  }
  for(int i : v[x]){
    if(i == fa) break;
    dfs(i, x, d + 1), sz[x] += sz[i];
    for(int j : s[i]){
      s[x].insert(j);
    }
  }
  for(int i : v[x]){
    if(i == fa) break;
    s1 = 0, s2 = 0;
    for(int j : s[i]){
      f(0, x, i, j);
    }
  }
}

void solve(){
  cin >> n; ans = 0;
  for(int i = 1; i <= n; i++){
    v[i].clear(), s[i].clear();
    fill(dp[i] + 1, dp[i] + 1 + n, 0);
  }
  bool f = 0;
  for(int i = 1, x, y; i < n; i++){
    cin >> x >> y;
    v[x].push_back(y);
    v[y].push_back(x);
    f |= !(x == i && y == i + 1);
  }
  if(!f){
    cout << "0\n";
    return ;
  }
  if(n <= 20){
    for(int i = 0; i < (1 << n); i += 2){
      for(int j = 0; j < n; j++){
        vis[j + 1] = (i >> j & 1);
      } s1 = 0, s2 = 1;
      dfss(1, 0, 0);
      (ans += s1 * s2 % MOD) %= MOD;
    }
    cout << ans << '\n';
    return ;
  }
  dfs(1, 0, 1), ans = 0;
  for(int i = 1; i <= n; i++){
    (ans += dp[1][i]) %= MOD;
  }
  cout << ans << '\n';
}

signed main(){
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
  cin >> c >> T;
  while(T--){
    solve();
  }
  return 0;
}
/*
0 1
19
5 18
15 2
6 13
12 1
2 8
19 18
7 19
18 14
19 17
6 2
16 19
15 5
12 10
11 3
10 9
4 12
8 12
11 12
*/
