#include<bits/stdc++.h>

using namespace std;

using ll = long long;
using pii = pair<int, int>;

const int MAXN = 21, MOD = 998244353;

int type, n;

struct Edge{
  int v, id;
};
vector<Edge> G[MAXN];

namespace sub1{

int t[MAXN], ans, res, sum;

int Power(int x, int y){
  int res = 1;
  for(; y; y >>= 1, x = 1ll * x * x % MOD){
  	if(y & 1) res = 1ll * res * x % MOD;
  }
  return res;
}

void DFS(int u, int f, int sta, int d){
  (sum += d) %= MOD;
  if(f && G[u].size() == 1) return t[u] = 1, void();
  int son = -1, c = 0, s = 0;
  for(const Edge &e : G[u]){
  	int v = e.v, id = e.id;
  	if(v != f){
  	  DFS(v, u, sta, d + ((sta >> id & 1) ^ 1));
  	  s += t[v];
  	  if(sta >> id & 1) son = v, c++; 
  	}
  }
  if(c != 1) return res = 0, void();
  t[u] = t[son] + 1;
  res = 1ll * res * t[son] % MOD * Power(s, MOD - 2) % MOD;
}

void Solve(){
  ans = 0;
  for(int i = 0; i < 1 << (n - 1); i++){
     sum = 0, res = 1;
     DFS(1, 0, i, 0);
     (ans += 1ll * sum * res % MOD) %= MOD;
  }
  cout << ans << '\n';
}

}

void Solve(){
  cin >> n;
  if(type == 6 || type == 7){
  	for(int i = 1, u, v; i < n; i++) cin >> u >> v;
    cout << 0 << '\n';
  }else if(type <= 5){
    for(int i = 1; i <= n; i++) G[i].clear();
    for(int i = 0, u, v; i < n - 1; i ++){
      cin >> u >> v;
      G[u].push_back({v, i}), G[v].push_back({u, i});
    }
    sub1::Solve();
  }
}

int main(){
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  //freopen("recallector.in", "r", stdin);
  ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
  int T; for(cin >> type >> T; T; Solve(), T--);
  return 0;
}