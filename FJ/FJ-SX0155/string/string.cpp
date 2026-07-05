#include<bits/stdc++.h>
using namespace std;
constexpr int N = 5505;
int n, k;
char s[N + 5];
int main() {
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  int c, t;
  cin >> c >> t;
  while(t--) {
    cin >> n >> k;
    for(int i = 1; i <= n; ++i) cin >> s[i];
    if(n == 1 && s[1] == 0) {
      if(k != 0) cout << "Impossible\n";
      else cout << 0 << endl;
    }
    if(n * (n - 1) / 2 + n - 1 > k) {
      cout << "Impossible\n";
    } else {
      int x = n * (n - 1) / 2 + n - 1, tot = 0;
      while(x < k) x += n - 1, ++tot;
      if(x == k) {
        cout << s;
        for(int i = 1; i <= tot; ++i) cout << 0;
        cout << endl;
      } else {
        cout << "Impossible\n";
      }
    }
  }
  return 0;
}
