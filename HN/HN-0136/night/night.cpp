/*
12pts
*/
#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1005;

int __Case, __T, n, m, a[MAXN], b[MAXN], c[MAXN];

void Solve() {
  cin >> n >> m;
  int ___ok = 0;
  for(int i = 1; i <= n; ++i) {
    cin >> a[i];
    ___ok ^= a[i];
  }
  for(int i = 1; i <= m; ++i) {
    cin >> b[i];
    ___ok ^= b[i];
  }
  if(___ok) {
    cout << "No\n";
    return;
  }
  for(int i = 0; i < (1 << (n - m)); ++i) {
    int h = n + 1, t = 2 * n;
    for(int j = 1; j <= n; ++j) {
      c[n + j] = a[j];
    }
    for(int j = 0; j < n - m; ++j) {
      if((i >> j) & 1) {
        c[--h] = (c[t] ^ c[t - 1]);
        t -= 2;
      }else {
        c[++t] = (c[h] ^ c[h + 1]);
        h += 2;
      }
    }
    bool ok = 1;
    for(int j = h, k = 1; j <= t; ++j, ++k) {
      ok &= (c[j] == b[k]);
    }
    if(ok) {
      cout << "Yes\n";
      for(int j = 0; j < n - m; ++j) {
        cout << ((i >> j) & 1) + 1 << " ";
      }
      cout << "\n";
      return;
    }
  }
  cout << "No\n";
}

int main() {
  ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  for(cin >> __Case >> __T; __T--; Solve()) {
  }
  return 0;
}
