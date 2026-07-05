#include<bits/stdc++.h>

using namespace std;

const int MAX = 255;

int a[MAX], b[MAX], u[MAX];

int c, t, n, m;

namespace WK1{
  bool as = 0;
  void chk(int x){
    int ux = x, uu;
    for(int i = 1; i <= n; i++) u[i] = a[i];
    for(int i = 1; i <= (n - m); i++, x >>= 1){
      if(!(x & 1)){
        uu = u[1] ^ u[2];
        for(int j = 1; j <= n - i - 1; j++){
          u[j] = u[j + 2];
        }
        u[n - i] = uu;
      }else{
        uu = u[n - i + 1] ^ u[n - i];
        for(int j = n - i; j >= 2; j--) u[j] = u[j - 1];
        u[1] = uu;
      }
    }
    as = 1;
    for(int i = 1; i <= m; i++) as &= (u[i] == b[i]);
    if(as){
      cout << "Yes\n";
      for(int i = 1; i <= (n - m); i++, ux >>= 1){
        cout << (ux & 1) + 1 << ' ';
      }
      cout << '\n';
    }
  }
  void work(){
    cin >> n >> m;
    as = 0;
    for(int i = 1; i <= n; i++) cin >> a[i];
    for(int i = 1; i <= m; i++) cin >> b[i];
    if(n == m){
      as = 1;
      for(int i = 1; i <= n; i++){
        if(a[i] != b[i]) as = 0;
      }
      if(as){
        cout << "Yes\n\n";
      }
    }
    for(int i = 0; (i < (1 << (n - m))) && !as; i++){
      chk(i);
    }
    if(!as){
      cout << "No\n";
    }
  }
}

namespace WK2{
  void work(){
    cin >> n >> m;
    int ux = 0;
    for(int i = 1; i <= n; i++){
      cin >> a[i];
      ux ^= a[i];
    }
    for(int i = 1; i <= m; i++) cin >> b[i];
    if(ux == b[1]){
      cout << "Yes\n";
      for(int i = 1; i < n; i++){
        cout << 1 << ' ';
      }
      cout << '\n';
    }else{
      cout << "No\n";
    }
  }
}

void solve(){
  if(1 <= c && c <= 2){WK1::work();}
  else if(c == 3){WK2::work();}
}

int main(){
  ios::sync_with_stdio(false), cin.tie(0);
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  cin >> c >> t;
  while(t--){
    solve();
  }
  return 0;
}