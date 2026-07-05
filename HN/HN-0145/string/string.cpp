#include <bits/stdc++.h>

using namespace std;

const int N = 1e5 + 5;

int n, k, b[N], a[N], f[100][4000], lst[100][4000], dp[100][4000];

string ss;

void solve() {
  cin >> n >> k >> ss;
  ss = " " + ss;
  for (int i = 1; i <= n; i++) {
    b[i] = ss[i] - '0';
  }
  bool ans = 0;
  for (int len = n; len <= 15 && (ans == 0); len++) {
    for (int s = 0; s < (1 << len) && (ans == 0); s++) {
      for (int i = 1; i <= len; i++) {
        a[i] = ((s >> (i - 1)) & 1);
      }
      bool flag = 0;
      for (int i = 1; i + n - 1 <= len; i++) {
        bool dis = 0;
        for (int j = i, e = 1; j <= i + n - 1; e++, j++) {
          if (a[j] != b[e]) {
            dis = 1;
            break;
          }
        }
        if (dis == 0) {
          flag = 1;
          break;
        }
      }
      if (flag == 0) {
        continue;
      }
      int cnt = 0;
      for (int l = 1; l <= len && cnt <= k; l++) {
        for (int r = l; r <= len; r++) {
          int ooo = 0;
          for (int j = 1, e = l; j <= n && e <= r; e++, j++) {
            if (b[j] != a[e]) {
              if (b[j] > a[e]) {
                ooo = 1;
              } else {
                ooo = 2;
              }
              break;
            }
          }
          if (ooo == 1 || (ooo == 0 && (r - l + 1) < n)) {
            cnt++;
          }
          if (cnt > k) {
            break;
          }
        }
      }
      if (cnt == k) {
        for (int i = 1; i <= len; i++) {
          cout << a[i];
        }
        cout << "\n";
        ans = 1;
        break;
      }
    }
  }
  if (ans == 0) {
    cout << "Impossible\n";
  }
  return;
}

void get_d() {
  cin >> n >> k >> ss;
  ss = " " + ss;
  for (int i = 1; i <= n; i++) {
    a[i] = ss[i] - '0';
  }
  int o = 0, ans = 1e9;
  int sum = n * (n + 1) / 2;
  sum--;
  for (int i = 0; (i * (n - 1)) + sum <= k; i++) {
    int cnt = k - (i * (n - 1)) - sum;
    if (f[n - 1][cnt] == -1) {
      continue;
    }
    if (f[n - 1][cnt] + i < ans) {
      ans = f[n - 1][cnt] + i;
      o = i;
    }
  }
  if (ans == (int)1e9) {
    cout << "Impossible\n";
    return;
  }
  for (int i = 1; i <= n + o; i++) {
    cout << 0;
  }
  int cnt = k - (o * (n - 1)) - sum;
  for (; cnt != 0; cnt = lst[n - 1][cnt]) {
    cout << 1;
    for (int i = 1; i <= dp[n - 1][cnt]; i++) {
      cout << 0;
    }
  }
  cout << "\n";
}

int main() {
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  ios::sync_with_stdio(0);
  cin.tie(0), cout.tie(0);
  int c, T;
  cin >> c >> T;
  memset(f, -1, sizeof(f));
  f[0][0] = 0;
  for (int i = 1; i * (i + 1) / 2 <= (int)3005; i++) {
    int o = (i * (i + 1)) / 2;
    for (int j = 0; j <= 3005; j++) {
      f[i][j] = f[i - 1][j];
      dp[i][j] = dp[i - 1][j];
      lst[i][j] = lst[i - 1][j];
    }
    for (int j = o; j <= (int)3005; j++) {
      if (f[i][j - o] == -1) {
        continue;
      }
      if (f[i][j] == -1) {
        f[i][j] = f[i][j - o] + i + 1;
        lst[i][j] = j - o;
        dp[i][j] = i;
      } else if (f[i][j] > f[i][j - o] + i + 1) {
        f[i][j] = f[i][j - o] + i + 1;
        lst[i][j] = j - o;
        dp[i][j] = i;
      }
    }
  }
  for (; T--; ) {
    if (c >= 1 && c <= 3) {
      solve();
    }
    if (c >= 4 && c <= 6) {
      get_d();
    }
  }
  return 0;
}