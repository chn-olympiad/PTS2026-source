#include <bits/stdc++.h>
#define eb emplace_back
#define sz(x) int((x).size())
#define all(x) (x).begin(), (x).end()

using namespace std;
using LL = long long;

const int N = 210;

int c, T, n, k;
string s;

bool check(string t) {
  int ct = 0, fl = 0;
  for (int l = 0; l < sz(t); l++) {
    for (int r = l; r < sz(t); r++) {
      string d = t.substr(l, r - l + 1);
      if (d == s) fl = 1;
      else if (d < s) ct++;
    }
  }
  return ct == k && fl;
}
namespace Sub1 {
  void main() {
    for (int i = sz(s); i <= 15; i++) {
      for (int j = 0; j < (1 << i); j++) {
        string t;
        for (int k = 0; k < i; k++) t += '0' + (j >> k & 1);
        if (check(t)) {
          cout << t << '\n';
          return ;
        }
      }
    }
    cout << "Impossible\n";
  }
}

namespace Sub2 {
  const int N = 2010;
  int f[N][N], c[N];
  string ans;
  void print(int x, int y) {
    if (!y) {
      return ;
    }
    if (f[x][y] == f[x + 1][y]) {
      print(x + 1, y);
      return ;
    }
    if (y == c[x] && f[x][y] == x) {
      for (int i = 1; i <= x; i++) ans += "0";
      return ;
    }
    print(x, y - c[x]);
    ans += "1";
    for (int i = 1; i <= x; i++) {
      ans += "0";
    }
  }
  int cal(int x) {
    c[x] = 0;
    for (int i = 1; i <= x; i++) {
      c[x] += min(n - 1, i);
    }
    return c[x];
  }  
  void main() {
    if (n == 1 || k < n * (n + 1) / 2 - 1) {
      cout << "Impossible\n";
      return ;
    }
    int mx = 0;
    memset(f, 0x3f, sizeof f);
    for (int i = 1; cal(i) <= k; i++) {
      mx = i;
    }
    for (int i = mx; i >= 1; i--) {
      for (int j = c[i]; j <= k; j++) {
        f[i][j] = min(f[i + 1][j], f[i][j - c[i]] + i + 1);
        if (j == c[i] && i >= n) {
          f[i][j] = min(f[i][j], i);
        }
      }
    }
    ans = "";
    print(1, k);
    cout << ans << '\n';
  }
}

namespace Sub3 {
  const int N = 115, M = 2010, K = 55;
  int f[N][M][K][2];
  tuple<int, int, int, int, int> pre[N][M][N][2];
  string ans;
  void print(int i, int j, int l, int o) {
    if (i == 0) {
      return ;
    }
    auto [x, y, z, w, k] = pre[i][j][l][o];
    ans += '0' + k;
    print(x, y, z, w);
  }
  void main() {
    int lim = 100;
    memset(f, 0, sizeof f);
    f[0][0][0][0] = 1;
    for (int i = 0; i <= lim; i++) {
      for (int j = 0; j <= k; j++) {
        for (int l = 0; l <= n; l++) {
          for (int o = 0; o < 2; o++) {
            if (!f[i][j][l][o]) continue;
            if (j == k && o == 1) {
              ans = "";
              print(i, j, l, o);
              cout << ans << '\n';
              return ;
            }
            // tian 0
            if (j + i + 1 <= k) {
              f[i + 1][j + i + 1][0][o] = 1;
              pre[i + 1][j + i + 1][0][o] = {i, j, l, o, 0};
            }
            // tian 1
            int nx = min(l + 1, n), c;
            if (nx == n) c = n - 1;
            else c = i + 1;
            if (j + c <= k) {
              f[i + 1][j + c][nx][o || (nx == n)] = 1;
              pre[i + 1][j + c][nx][o || (nx == n)] = {i, j, l, o, 1};
            }
          }
        }
      }
    }
    cout << "Impossible\n";
  }
}

namespace FloatingMoon {
  void solve() {
    cin >> n >> k;
    cin >> s;
    if (c <= 3) {
      Sub1::main();
      return ;
    }
    else if (c <= 6) {
      Sub2::main();
      return ;
    }
    else if (c <= 9) {
      Sub3::main();
    }
  }
  void main() {
    cin >> c >> T;
    while (T--) {
      solve();
    }
  }
}

int main() {
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  cin.tie(0)->sync_with_stdio(0);
  FloatingMoon::main();
}