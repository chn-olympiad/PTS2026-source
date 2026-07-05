#include <bits/stdc++.h>
#define int long long

using namespace std;

const int N = 3005;

void solve1() {
  int n, k;
  string s;
  cin >> n >> k >> s;
  for (int len = n; len <= 15; len++) {
    for (int i = 0; i < (1 << len); i++) {
      string t;
      for (int j = 0, I = i; j < len; j++, I >>= 1) {
        t += (I & 1) ^ 48;
      }
      if (t.find(s) == string::npos) {
        continue;
      }
      int cnt = 0;
      for (int l = 0; cnt <= k && l < len; l++) {
        string u;
        for (int r = l; cnt <= k && r < len; r++) {
          u += t[r];
          if (u < s) {
            cnt++;
          } else {
            break;
          }
        }
      }
      if (cnt == k) {
        cout << t << '\n';
        return;
      }
    }
  }
  cout << "Impossible\n";
}

int dp[N][N];
pair<int, int> from[N][N];

void solve2() {
  int n, k;
  string s;
  cin >> n >> k >> s;
  if (k < n * (n + 1) / 2 - 1) {
    cout << "Impossible\n";
    return;
  }
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      dp[i][j] = 1145141919810;
      from[i][j] = {-1, -1};
    }
  }
  dp[n * (n + 1) / 2 - 1][n - 1] = n;
  for (int i = 0; i <= k; i++) {
    for (int j = n - 1; j; j--) {
      // if (dp[i][j] < 11451410) {
      //   cout << i << ' ' << j << ' ' << dp[i][j] << '\n';
      // }
      if (dp[i + j][min(n - 1, j + 1)] > dp[i][j] + 1) {
        from[i + j][min(n - 1, j + 1)] = {i, j};
        dp[i + j][min(n - 1, j + 1)] = dp[i][j] + 1;
      }
      if (dp[i][1] > dp[i][j] + 1) {
        from[i][1] = {i, j};
        dp[i][1] = dp[i][j] + 1;
      }
    }
  }
  string t;
  int i = k, j = 0;
  for (int l = 1; l < n; l++) {
    if (dp[i][l] < dp[i][j]) {
      j = l;
    }
  }
  while (i > 0) {
    if (from[i][j].second > j) {
      t += '1';
    } else {
      t += '0';
    }
    int l = from[i][j].second;
    i = from[i][j].first, j = l;
  }
  t.pop_back();
  reverse(t.begin(), t.end());
  cout << s << t << '\n';
}

void solve(double t) {
  int n, k;
  string s;
  cin >> n >> k >> s;
  int i = 0;
  string ans = "Impossible\n";
  while (clock() < t * CLOCKS_PER_SEC) {
    for (int len = 0; (len + s.size() < ans.size() || ans[0] == 'I') && clock() < t * CLOCKS_PER_SEC && len < 20; len++) {
      int I = i;
      bool ok = 0;
      for (int j = 0; j <= len; j++) {
        string t, a, b;
        for (int k = 0; k < j; k++, I >>= 1) {
          b += (I & 1) ^ 48;
        }
        for (int k = j; k < len; k++, I >>= 1) {
          a += (I & 1) ^ 48;
        }
        if (I) {
          break;
        }
        reverse(a.begin(), a.end());
        reverse(b.begin(), b.end());
        t = a + s + b;
        getchar();
        int cnt = 0;
        for (int l = 0; cnt <= k && l < t.size(); l++) {
          string u;
          for (int r = l; cnt <= k && r < t.size(); r++) {
            u += t[r];
            if (u < s) {
              cnt++;
            } else {
              break;
            }
          }
        }
        // cerr << t << ' ' << j << ' ' << a << ' ' << s << ' ' << b << ' ' << i << ' ' << cnt << ' ' << k << "??\n";
        if (cnt <= k) {
          ok = 1;
        }
        if (cnt == k) {
          ans = t;
          goto end;
        }
      }
      if (!ok) {
        goto end;
      }
    }
  end:
    i++;
  }
  cout << ans << '\n';
}

signed main() {
  ios::sync_with_stdio(0);
  cin.tie(0), cout.tie(0);
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  int c, t;
  cin >> c >> t;
  for (int i = 1; i <= t; i++) {
    if (c <= 3) {
      solve1();
    } else if (c <= 6) {
      solve2();
    } else {
      solve(i * 0.9 / t);
    }
  }
}