#include <bits/stdc++.h>

using namespace std;

const int kN = 255;

deque <int> q;
int s[2][kN], top[2], ans[kN], tot[kN];
int a[kN], b[kN], sum[kN];
int c, T, n, m, cnt;

void Solve () {
  for (int i = 1; i <= n; ++i) {
    cin >> a[i];
  }
  for (int i = 1; i <= m; ++i) {
    cin >> b[i];
    if (n == m && a[i] != b[i]) {
      cout << "No\n";
      return ;
    }
  }
  if (n < m) { cout << "No\n"; return ; }
  if (n == m) { cout << "Yes\n\n"; return ; }

  if (m == 1) {
    int res = 0;
    for (int i = 1; i <= n; ++i) res ^= a[i];
    if (res == b[1]) {
      cout << "Yes\n";
      for (int i = 1; i < n; ++i) cout << "1 ";
      cout << '\n';
    } else {
      cout << "No\n";
    }
  } else if (m == 2) {
    for (int i = 1; i <= n; ++i) sum[i] = (sum[i - 1] ^ a[i]);
    
    int t1 = b[1], t2 = b[2];
    for (int i = 1; i <= n; ++i) {
      for (int j = i; j <= n; ++j) {
        if (i == 1 && j == n) continue;
        if ((sum[j] ^ sum[i - 1]) == t2 && (sum[n] ^ sum[j] ^ sum[i - 1]) == t1) {
          swap (t1, t2);
        }
        if ((sum[j] ^ sum[i - 1]) == t1 && (sum[n] ^ sum[j] ^ sum[i - 1]) == t2) {
          // cout << i << ' ' << j << '\n';

          cnt = 0;
          top[0] = i - 1, top[1] = n - j;
          for (; top[0] > 1 || top[1] > 1; ) {
            if (top[0] > 1) top[1] += top[0] / 2, ans[++cnt] = 1, tot[cnt] = top[0] / 2, top[0] %= 2;
            if (top[1] > 1) top[0] += top[1] / 2, ans[++cnt] = 2, tot[cnt] = top[1] / 2, top[1] %= 2;
          }
          if (!top[0] || !top[1]) {
            // cout << i << ' ' << j << '\n';
            top[0] = (top[1] ? j - i + 1 : 0), top[1] = (top[0] ? 0 : j - i + 1);
            for (; top[0] > 1 || top[1] > 1; ) {
              if (top[0] > 1) top[1] += top[0] / 2, ans[++cnt] = 1, tot[cnt] = top[0] / 2, top[0] %= 2;
              if (top[1] > 1) top[0] += top[1] / 2, ans[++cnt] = 2, tot[cnt] = top[1] / 2, top[1] %= 2;
            }
            if ((!top[0] || !top[1]) && ((b[1] == (sum[j] ^ sum[i - 1]) && top[0]) || (b[2] == (sum[j] ^ sum[i - 1]) && top[1]))) {
              cout << "Yes\n";
              for (int l = 1, lst; l <= cnt; ++l) {
                for (int r = 1; r <= tot[l]; ++r) cout << ans[l] << ' ';
                ans[l] = tot[l] = 0;
              }
              cout << '\n';
              return ;
            }
          }
          for (int i = 1; i <= cnt; ++i) ans[i] = tot[i] = 0;
        }
      }
    }
    cout << "No\n";
  } else {
    int res = 0;
    for (int i = 1; i <= n; ++i) res ^= a[i];
    for (int j = 1; j <= m; ++j) res ^= b[j];
    if (res == 0) {
      cout << "Yes\n";
      for (int i = 1; i <= n - m; ++i) cout << 2 << ' ';
    } else {
      cout << "No";
    }
    cout << '\n';
  }
}

int main () {
  freopen ("night.in", "r", stdin);
  freopen ("night.out", "w", stdout);
  cin.tie (0), cout.tie (0);

  for (cin >> c >> T; T--; ) {
    cin >> n >> m;
    Solve ();
  }
  return 0;
}