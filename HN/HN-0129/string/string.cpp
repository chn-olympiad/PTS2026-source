#include <bits/stdc++.h>

using namespace std;
using ll = long long;

void FileIO (string s) {
  freopen((s + ".in").c_str(), "r", stdin);
  freopen((s + ".out").c_str(), "w", stdout);
}

int TestID, T, n, q, now;
string s, ans, ans_;

bool check (string t) {
  if (int(t.find(s)) == -1) return 0;
  // cout << "!";
  int m = t.size(), sum = 0;
  for (int i = 0; i < m; i++) {
    for (int j = i, k = 0; j < m && k < n; j++, k++) {
      if (t[j] == s[k]) {
        sum += (k != n - 1);
        continue;
      } else if (t[j] < s[k]) sum += m - j;
      break;
    }
    // cout << i << ' ' << sum << '\n';
    if (sum > q) return 0;
  }
  return (sum == q);
}

void dfs (int x, string t) {
  if (ans != "Impossible") return ;
  if (x == now + 1) {
    if (check(t)) ans = t;
    return;
  }
  dfs(x + 1, t + '0'), dfs(x + 1, t + '1');
}

void Solve () {
  cin >> n >> q >> s, ans = "Impossible";
  // cout << check("10") << '\n';
  if (TestID <= 3) {
    for (now = n; now <= 15; now++) dfs(1, "");
    cout << ans;
  } else if (TestID <= 6) {
    if (n == 1) {
      cout << ans;
      return ;
    }
    now = (1 + n) * n / 2 - 1;
    if (q < now) cout << ans;
    else {
      ans = "";
      for (int i = 1; i <= (q - now) / (n - 1) + n; i++) ans += '0', ans_ += '0';
      q = (q - now) % (n - 1);
      int q_ = q;
      while (q) {
        ans += '1';
        for (int i = 1; i <= n; q -= i, i++) {
          if (q < i) break;
          ans += '0';
        }
      }
      if (ans_.size() > n && q_) {
        ans_.pop_back(), q = q_ + n - 1;
        while (q) {
          ans_ += '1';
          for (int i = 1; i <= n; q -= i, i++) {
            if (q < i) break;
            ans_ += '0';
          }
        }
        if (ans_.size() < ans.size()) ans = ans_;
      }
      cout << ans;
    }
  }
}

signed main () {
  ios::sync_with_stdio(0), cin.tie(0);
  FileIO("string");
  // Solve();
  for (cin >> TestID >> T; T--; Solve(), cout << '\n') {}
  return 0;
}
