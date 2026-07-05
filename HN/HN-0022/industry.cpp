#include <bits/stdc++.h>
using namespace std;
void File(){
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
}
const int kN = 1e5 + 7;
vector<int> ve[kN];
int cid, n, m;
namespace Sub1{
  vector<int> ve[kN];
  int cnt[kN], rt, a[5], b[5];
  void main(){
    cin >> n;
    for(int i = 1, u, v; i < n; i++){
      cin >> u >> v;
      ve[u].push_back(v), ve[v].push_back(u);
      ++cnt[u], ++cnt[v];
    }
    for(int i = 1; i <= n; i++) if(cnt[i] == n - 1) rt = i;
    cin >> m;
    while(m--){
      int s, t, _ox, _oy, r;
      cin >> s >> t >> _ox >> _oy >> r;
      int m1 = 0, m2 = 0;
      if(s == t){
        cout << 1 << '\n'; continue;
      }
      a[++m1] = s, b[++m2] = t;
      if(_ox){
        if(s == rt) a[++m1] = t;
        else{
          a[++m1] = rt;
          if(t != rt) a[++m1] = t;
        }
      }
      if(_oy){
        if(t == rt) b[++m2] = s;
        else{
          b[++m2] = rt;
          if(s != rt) b[++m2] = s;
        }
      }
      int ans = 0;
      for(int i = 1; i <= m1; i++){
        for(int j = 1; j <= m2; j++){
          if(a[i] == b[j]) ++ans;
          else{
            if(a[i] == rt) ans += (r >= 2);
            else if(b[j] == rt) ans += (r >= 2);
            else ans += (r >= 3);
          }
        }
      }
      cout << ans << '\n';
    }
  }
}
namespace Sub2{
  vector<int> ve[kN];
  int dep[kN], jump[kN][21];
  void dfs(int x, int fa){
    dep[x] = dep[fa] + 1;
    jump[x][0] = fa;
    for(int j = 1; j <= 20; j++){
      jump[x][j] = jump[jump[x][j - 1]][j - 1];
    }
    for(int j : ve[x]){
      if(j == fa) continue;
      dfs(j, x);
    }
  }
  int Lca(int x, int y){
    if(x == y) return x;
    if(dep[x] < dep[y]) swap(x, y);
    for(int j = 20; j >= 0; j--){
      if(dep[jump[x][j]] >= dep[y]) x = jump[x][j];
    }
    if(x == y) return x;
    for(int j = 20; j >= 0; j--){
      if(jump[x][j] != jump[y][j]) x = jump[x][j], y = jump[y][j];
    }
    return jump[x][0];
  }
  void main(){
    cin >> n;
    for(int i = 1, u, v; i < n; i++){
      cin >> u >> v;
      ve[u].push_back(v), ve[v].push_back(u);
    }
    dfs(1, 0);
    cin >> m;
    while(m--){
      int s, t, _ox, _oy, r;
      cin >> s >> t >> _ox >> _oy >> r;
      int z = Lca(s, t);
      if(s == t){
        cout << 1 << '\n'; continue;
      }
      if(_ox && _oy){
        cout << dep[s] + dep[t] - dep[z] - dep[jump[z][0]] << '\n';
      }
      else if(_ox || _oy) cout << 1 << '\n';
      else cout << 0 << '\n';
    }
  }
}
int dep[kN], jump[kN][21];
void dfs(int x, int fa){
  dep[x] = dep[fa] + 1;
  jump[x][0] = fa;
  for(int j = 1; j <= 20; j++){
    jump[x][j] = jump[jump[x][j - 1]][j - 1];
  }
  for(int j : ve[x]){
    if(j == fa) continue;
    dfs(j, x);
  }
}
signed main(){
  File();
  ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
  cin >> cid;
  if(cid == 1){
    Sub1::main();
    return 0;
  }
  if(cid == 2){
    Sub2::main();
    return 0;
  }
  cin >> n;
  for(int i = 1, u, v; i < n; i++){
    cin >> u >> v; ve[u].push_back(v), ve[v].push_back(u);
  }
  dfs(1, 0);
  cin >> m;
  while(m--){
    int s, t, _ox, _oy, r;
    cin >> s >> t >> _ox >> _oy >> r;
    if(s == t) cout << (r == n) << '\n';
    else{
      if(jump[s][0] == t  || jump[t][0] == s) cout << 1 << '\n';
      else cout << 0 << '\n';
    }
  }
  return 0;
}