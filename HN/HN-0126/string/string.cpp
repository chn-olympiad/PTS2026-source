#include <bits/stdc++.h>

using namespace std;

const int MAXN = 205, MAXK = 3005;

string s;
int subtask, T, n, k;

namespace Solution1{

  int Check(int m, int u) {
    for (int i = 0; i < min(n, m); i++) {
      int x = s[i] - '0', y = ((u >> i) & 1);
      if (x != y) return (y < x);
    }
    return (m < n ? 1 : (m > n ? 0 : 2));
  }

  int get(int u, int r) {
    return u & ((1 << (r + 1)) - 1);
  }

  void solve() {
    for (int i = n; i <= 15; i++) {
      for (int u = 0; u < (1 << i); u++) {
        int cnt = 0; bool f = 0;
        for (int l = 0; l < i; l++) {
          for (int r = l; r < i; r++) {
            int res = Check(r - l + 1, (get(u, r) ^ get(u, l - 1)) >> l);
            cnt += (res == 1), f |= (res == 2);
          }
        }
        if (cnt == k && f) {
          //cout << "Yes";
          for (int x = 0; x < i; x++) cout << ((u >> x) & 1);
          cout << '\n';
          return ;
        }
      }
    }
    cout << "Impossible\n";
  }
}

namespace Solution2 {
  int dp[MAXK], zt[MAXK];

  void solve() {
    k -= n * (n + 1) / 2 - 1;
    if (k < 0) {
      cout << "Impossible\n";
      return ;
    }
    cout << s;
    for (int i = 1; i <= k; i++) {
      dp[i] = 999989;
      for (int j = 1; j * (j + 1) / 2 <= i && j < n; j++) {
        int s = dp[i - j * (j + 1) / 2] + j + 1;
        if (s < dp[i]) {
          dp[i] = s, zt[i] = j;
        }
      }
    }
    /*for (int len = n - 1; k; ) {
      if (k >= len) k -= len, len = min(len + 1, n - 1), cout << 0;
      else len = 1, cout << 1;
      cout << k << ' ';
    }
    cout << '\n';*/
    int ans = 1e9, cnt = 0;
    for (int c = 0, tk = k; tk >= 0; c++, tk -= n - 1) {
      if (c + dp[tk] < ans) {
        ans = dp[tk] + c, cnt = c;
      }
    }
    k -= cnt * (n - 1);
    while (cnt--) cout << 0;
    for (; k; k -= zt[k] * (zt[k] + 1) / 2) {
      //cout << zt[k] << ' ' << k << " | ";
      cout << 1;
      for (int c = zt[k]; c--; ) cout << 0;
    }
    cout << '\n';
  }
}

void Solve() {
  cin >> n >> k >> s;
  if (subtask <= 3) Solution1::solve();
  else if (subtask <= 6) Solution2::solve();
  else cout << "Impossible\n";
}

int main() {
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  ios::sync_with_stdio(0), cin.tie(0);
  for (cin >> subtask >> T; T--; ) {
    Solve();
  }
  return 0;
}