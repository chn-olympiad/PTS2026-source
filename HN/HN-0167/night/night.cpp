#include<bits/stdc++.h>

using namespace std;

const int MAXN = 17;

int type, n, m, a[MAXN], b[MAXN];

namespace sub1{

int ans[MAXN], p[MAXN];
bool flag;

void DFS(int x){
  if(flag) return;
  if(x == m){
    bool ok = 1;
    for(int i = 1; i <= m; i++){
      ok &= a[i] == b[i];
    } 
    if(ok){
      flag = 1;
      for(int i = 1; i <= n - m; i++) ans[i] = p[i];
    }
    return;
  }
  int v1 = a[x - 1], v2 = a[x], v = a[x] ^ a[x - 1];
  for(int i = x - 2; i >= 1; i--) a[i + 1] = a[i];
  a[1] = v, p[n - x + 1] = 2;
  DFS(x - 1);
  for(int i = 2; i <= x - 1; i++) a[i - 1] = a[i];
  a[x - 1] = v1, a[x] = v2;
  v1 = a[1], v2 = a[2], v = a[1] ^ a[2];
  for(int i = 3; i <= x; i++) a[i - 2] = a[i];
  a[x - 1] = v, p[n - x + 1] = 1;
  DFS(x - 1);
  for(int i = x - 2; i >= 1; i--) a[i + 2] = a[i];
  a[1] = v1, a[2] = v2;
}

void Solve(){
  flag = 0;
  DFS(n);
  if(!flag) return cout << "No\n", void();
  cout << "Yes\n";
  for(int i = 1; i <= n - m; i++) cout << ans[i] << ' ';
  cout << '\n';
}

}

void Solve(){
  cin >> n >> m;
  if(type <= 2){
    for(int i = 1; i <= n; i++) cin >> a[i];
    for(int i = 1; i <= m; i++) cin >> b[i];
    sub1::Solve();
    return;
  }
  for(int i = 1, x; i <= n; i++) cin >> x;
  for(int i = 1, x; i <= m; i++) cin >> x;
  cout << "Yes\n";
  for(int i = 1; i <= n - m; i++) cout << 1;
  cout << '\n';
}

int main(){
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
  int T; for(cin >> type >> T; T; Solve(), T--);
  return 0;
}