#include<bits/stdc++.h>
using namespace std;
const int N = 255;
int n,m,a[N],b[N],c[N];
void solve(){
  cin >> n >> m;
  int sa = 0,sb = 0;
  for (int i = 1;i <= n;i++){
    cin >> a[i];
    sa ^= a[i];
  }
  for (int i = 1;i <= m;i++){
    cin >> b[i];
    sb ^= b[i];
  }

  if (sa ^ sb){
    cout << "No\n";
    return;
  }
  if (m == 1){
    cout << "Yes\n";
    for (int i = 1;i < n;i++){
      cout << "1 ";
    }
    cout << "\n";
    return;
  }
  if (n <= 16){
    for (int i = 0;i < (1 << (n - m));i++){
      int l = n + 1,r = 2 * n;
      for (int j = 1;j <= n;j++){
        c[j + n] = a[j];
      }
      for (int j = 0;j < n - m;j++){
        (i & (1 << j))?(c[--l] = c[r] ^ c[r - 1],r -= 2):(c[++r] = c[l] ^ c[l + 1],l += 2);
      }
      bool fl = 1;
      for (int j = l;j <= r;j++){
        if (c[j] ^ b[j - l + 1]){
          fl = 0;
          break;
        }
      }
      
      if (fl){
        cout << "Yes\n";
        for (int j = 0;j < n - m;j++){
          cout << 1 + ((i >> j) & 1) << " ";
        }
        cout << "\n";
        return;
      }
    }
  }
  cout << "No\n";
}
signed main(){
  freopen("night.in","r",stdin);
  freopen("night.out","w",stdout);
  int c,t;
  for (cin >> c >> t;t--;){
    solve();
  }
}