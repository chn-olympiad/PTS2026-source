#include <bits/stdc++.h>
using namespace std;
void File(){
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
}
const int kN = 210;
int cid, n, k, a[kN], b[kN], c[kN];
namespace Sub1{
  bool check2(int m){
    for(int i = 1; i <= m; i++){
      if(a[i] != c[i]){
        if(a[i] < c[i]) return false;
        return true;
      }
    }
    return (m < n);
  }
  bool check(int len){
    bool f = 0;
    for(int i = 1; i + n - 1 <= len ;i++){
      bool fg = 1;
      for(int j = i; j <= i + n - 1; j++){
        if(b[j] != a[j - i + 1]){
          fg = 0; break;
        }
      }
      if(fg) f = 1;
    }
    if(!f) return false;
    int cnt = 0;
    for(int i = 1; i <= len; i++){
      for(int j = 0; i + j <= len; j++){
        c[j + 1] = b[i + j];
        if(check2(j + 1)) ++cnt;
      }
    }
    return (cnt == k);
  }
  void main(){
    for(int len = n; len <= 15; len++){
      for(int s = 0; s < (1 << len); s++){
        for(int k = 1; k <= len; k++){
          b[k] = ((s >> (k - 1)) & 1); 
        }
        if(check(len)){
          for(int i = 1; i <= len; i++) cout << b[i];
          cout << '\n';
          return ;
        }
      }
    }
    cout << "Impossible\n";
  }
}
void solve(){
  cin >> n >> k;
  for(int i = 1; i <= n; i++){
    char ch; cin >> ch; a[i] = ch - '0';
  }
  if(cid <= 3){
    Sub1::main();
    return ;
  }
  cout << "Impossible\n";
}
signed main(){
  File();
  ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
  int T;
  cin >> cid >> T;
  while(T--) solve();
  return 0;
}