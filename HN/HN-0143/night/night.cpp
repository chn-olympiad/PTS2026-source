#include <bits/stdc++.h>
#define ll long long
using namespace std;
const ll kM = 1e5 + 5;
ll cc, q, n, m, a[kM], b[kM], c[kM];
bool check(){
  for(int i = 1; i <= m; i++){
    if(b[i] != c[i]) return 0;
  }
  return 1;
}
int main(){
  ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  cin >> cc >> q;
  while(q--){
    cin >> n >> m;
    for(int i = 1; i <= n; i++){
      cin >> a[i];
    }
    for(int i = 1; i <= m; i++){
      cin >> b[i];
    }
    ll tmp = 0;
    for(int i = 0; i < (1 << (n - m)); i++){
      ll cnt = n;
      for(int j = 1; j <= n; j++){
        c[j] = a[j];
      }
      for(int j = 1; j <= n - m; j++){
        if(!((i >> (j - 1)) & 1)){
          c[cnt + 1] = c[1] ^ c[2];
          for(int k = 1; k <= cnt - 1; k++){
            c[k] = c[k + 2];
          }
          cnt--;
        } else{
          c[0] = c[cnt] ^ c[cnt - 1];
          for(int k = cnt - 1; k >= 1; k--){
            c[k] = c[k - 1];
          }
          cnt--;
        }
      }
      if(check()){
        cout << "YES\n";
        for(int j = 1; j <= n - m; j++){
          cout << (((i >> (j - 1)) & 1) + 1) << " ";
        }
        cout << "\n";
        tmp = 1;
        break;
      }
    }
    if(!tmp) cout << "NO\n";
  }
  return 0;
}