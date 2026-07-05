#include <bits/stdc++.h>
using namespace std;

int c, t, n, m, arr[255], brr[255];

int main() {
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  for(cin >> c >> t; t--; ) {
    cin >> n >> m;
    for(int i = 1; i <= n; i++) cin >> arr[i];
    for(int i = 1; i <= m; i++) cin >> brr[i];
    if(m == 1) {
      for(int i = 1; i <= n; i++) brr[1] ^= arr[i];
      if(brr[1]) {
        cou << "No" << '\n';
      }else {
        cout << "Yes" << '\n';
        for(int i = 1; i < n; i++) cout << 1 << ' ';
        cout << '\n';
      }
    }else cout << "No" << '\n';
  }
  return 0;
}
