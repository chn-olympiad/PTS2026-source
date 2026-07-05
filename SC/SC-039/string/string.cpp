#include <bits/stdc++.h>
using namespace std;

namespace bf {
  void solve() {
    int n, k; cin >> n >> k;
    string s; cin >> s;
    for (int i = n; i <= 15; i++) {
      for (int j = 0; j < (1 << i); j++) {
        int flag = 0;
        string str;
        for (int k = 0; k < i; k++) str += char('0' + (j >> k & 1));
        for (int j = 0; j + n - 1 < i; j++) {
          if (str.substr(j, n) == s) {
            flag = 1;
            break;
          }
        }
        if (!flag) continue;
        int cnt = 0;
        for (int l = 0; l < i && cnt <= k; l++) for (int r = l; r < i; r++) {
          int len = r - l + 1;
          cnt += (str.substr(l, len) < s);
          if (cnt > k) break;
        }
        if (cnt == k) {
          cout << str << endl;
          return;
        }
      }
    }
    cout << "Impossible" << endl;
  }
}

namespace sub0 {
  void solve() {
    int n, k; cin >> n >> k;
    string s; cin >> s;
    int base = n * (n - 1) / 2 + n - 1;
    if (k < base) {
      cout << "Impossible" << endl;
      return;
    }
    int m = k + 2;
    vector<int> vec(k + 5);
    for (int i = 1; i <= m; i++) {
      for (int j = 1; j < i; j++)
         vec[i] += min(j, n - 1);
    }

    vector<int> dp(k + 1, 1e9), from(k + 1);
    dp[0] = 0;
    for (int i = 2; i <= m; i++) {
      for (int j = 0; j + vec[i] <= k; j++) {
        if (dp[j + vec[i]] > dp[j] + i) {
          dp[j + vec[i]] = dp[j] + i;
          from[j + vec[i]] = i;
        }
      }
    }
    int cur = k;
    string ans;
    while (cur) {
      int pre = from[cur];
      string a = "1";
      for (int i = 1; i < pre; i++) a += "0";
      ans = a + ans;
      cur -= vec[pre];
    }
    for (int i = 1; i < ans.size(); i++) cout << ans[i];
    cout << endl;
  }
}


namespace sub1 {
  void solve() {
    int n, k; cin >> n >> k;
    string s; cin >> s;
    for (int sum = 0; sum <= 200; sum++) {
      for (int i = 0; i <= sum; i++) {
        for (int x = 0; x <= sum - i; x++) {
          int j = sum - i - x;
          int len = sum + n;
          int w = 0;
          for (int k = 1; k <= i; k++) {
            w += (len - (k - 1));
          }
          for (int k = 1; k <= n; k++) {
            if (k == 1) continue;
            w += (j + n - (k - 1));
          }
          for (int k = 1; k <= j; k++) {
            w += (j - (k - 1));
          }
          if (w == k) {
            while (i--) cout << "0";
            cout << s;
            while (j--) cout << "0";
            cout << endl;
            return;
          }
        }
      }
    }
    cout << "Impossible" << endl;
  }
}


namespace sub01 {
  void solve() {
    int n, k; cin >> n >> k;
    string s; cin >> s;
    int pre = 0, suf = 0;
    for (char c : s) {
      if (c == '0') pre++;
      else suf++;
    }
    array<map<int, string>, 7> mp;
    mp[0][0] = "";
    mp[2][1] = "01";
    mp[3][3] = "001";
    mp[4][2] = "0101";
    mp[4][6] = "0001";
    mp[5][4] = "00101";
    mp[5][10] = "00001";
    for (int sum = 0; sum <= 200; sum++) {
      for (int i = 0; i <= sum; i++) for (int x : {0, 2, 3, 4, 5}) {
        int j = sum - i - x;
        if (j > 12 || j < 0) continue;
        int w = 0;
        for (int k = 1; k <= i; k++) {
          w += (sum - x + n - (k - 1));
        }
        for (int k = 1; k <= pre; k++) {
          w += (pre - (k - 1));
        }
        w += suf - 1;
        if (w == k && j == 0) {
          while (i--) cout << "0";
          cout << s << endl;
          return;
        }
        if (k - w < 0) continue;
        int m = j - 1;
        for (int st = 0; st < (1 << m); st++) {
          string str = "0";
          int cnt = 0;
          for (int k = 0; k < m; k++) str += char('0' + (st >> k & 1));
          for (int l = 0; l <= m; l++) for (int r = l; r <= m; r++) {
            int len = r - l + 1;
            cnt += (str.substr(l, len) < s);
          }
          if (mp[x].count(k - w - cnt)) {
            cout << mp[x][k - w - cnt];
            while (i--) cout << "0";
            cout << s;
            cout << str << endl;
            return;
          }
        }
      }
    }
    cout << "Impossible" << endl;
  }
}


namespace ac {
  void solve() {
    
  }
}


void solve(int c) {
  if (c <= 3) bf::solve();
  else if (c <= 6) sub0::solve();
  else if (c <= 9) sub1::solve();
  else if (c <= 12) sub01::solve();
  else ac::solve();
}

signed main() {
  ios::sync_with_stdio(0), cin.tie(0);

  freopen("string.in", "r", stdin),
  freopen("string.out", "w", stdout);

  int c, T; cin >> c >> T; while (T--) solve(c);
  return 0;
}