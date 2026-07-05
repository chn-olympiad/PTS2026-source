#include <bits/stdc++.h>
using namespace std;
void File(){
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
}
const int kN = 310;
int cid, n, m, a[kN], b[kN];
namespace Sub1{
  int c[kN], stk[kN], ans[kN], fg = 0, top = 0;
  void dfs(int x){
    if(fg) return ;
    if(x == n - m + 1){
      int L = 1, R = n;
      for(int i = L; i <= R; i++) c[i] = a[i];
      for(int i = 1; i <= top; i++){
        if(stk[i] == 1){
          L += 2; c[++R] = c[L - 2] ^ c[L - 1];
        }
        else{
          R -= 2;
          c[--L] = c[R + 1] ^ c[R + 2];
        }
      }
      bool f = 1;
      for(int i = L; i <= R; i++){
        if(c[i] != b[i - L + 1]){f = 0; break;}
      }
      if(f){
        fg = 1; 
        for(int i = 1; i <= n - m; i++) ans[i] = stk[i];
      }
      return ;
    }
    stk[++top] = 1;
    dfs(x + 1);
    top--;
    stk[++top] = 2;
    dfs(x + 1);
    top--;
  }
  void main(){
    fg = top = 0;
    dfs(1);
    if(fg){
      cout << "Yes\n";
      for(int i = 1; i <= n - m; i++) cout << ans[i] << ' ';
      cout << '\n';
    }
    else cout << "No\n";
  }
}
void solve(){
  cin >> n >> m;
  for(int i = 1; i <= n; i++) cin >> a[i];
  for(int i = 1; i <= m; i++) cin >> b[i];
  if(m == 1){
    int x = 0;
    for(int i = 1; i <= n; i++) x ^= a[i];
    if(x == b[1]){
      cout << "Yes\n";
      for(int i = 1; i <= n - m; i++) cout << 1 << ' ';
      cout << '\n';
    }
    else cout << "No\n";
    return ;
  }
  if(cid <= 2){
    Sub1::main();
    return ;
  }
}
signed main(){
  File();
  ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
  int T = 1; 
  cin >> cid >> T;
  while(T--) solve();
  return 0;
}