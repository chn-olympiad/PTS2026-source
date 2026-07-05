#include <bits/stdc++.h>
using namespace std;
#define endl '\n'

namespace bf {
  void solve() {
    int n, m; cin >> n >> m;
    vector<int> a(n), b(m);
    for (int &i : a) cin >> i;
    for (int &i : b) cin >> i;
    queue<pair<vector<int>, vector<int>>> q;
    q.push({a, {}});
    while (!q.empty()) {
      auto [u, res] = q.front(); q.pop();
      if (u == b) {
        cout << "Yes" << endl;
        for (int i : res) cout << i << ' ';
        cout << endl;
        return;
      }
      vector<int> vec;
      int k = u.size() - 1;
      if (k < b.size() || k < 1) continue;
      vec.push_back(u[k] ^ u[k - 1]);
      for (int i = 0; i <= k - 2; i++) vec.push_back(u[i]);
      res.push_back(2);
      q.push({vec, res});
      vec.clear();
      for (int i = 2; i <= k; i++) vec.push_back(u[i]);
      vec.push_back(u[0] ^ u[1]);
      res.back() = 1;
      q.push({vec, res});
    }

    cout << "No" << endl;
  }
}

namespace sub1 {
  void solve() {
    int n, m; cin >> n >> m;
    vector<int> a(n), b(m);
    int res = 0;
    for (int &i : a) cin >> i, res ^= i;
    for (int &i : b) cin >> i, res ^= i;
    if (res == 0) {
      cout << "Yes" << endl;
      for (int i = 1; i <= n - m; i++) cout << 1 << ' ';
      cout << endl;
    } else {
      cout << "No" << endl;
    }
  }
}

namespace sub2 {
  void solve() {
    int n, m; cin >> n >> m;
    vector<int> a(n), b(m);
    int res = 0;
    for (int &i : a) cin >> i, res ^= i;
    for (int &i : b) cin >> i, res ^= i;
    if (res != 0) {
      cout << "No" << endl;
    } else {
      int x = b[0], y = b[1];
      for (int i = 0; i < n; i++) {
        int w = 0;
        for (int j = i; j < n; j++) {
          w ^= a[j];
          if (w == x && ((j - i + 1) % 3 == 1) && n % 3 == 2 && (i % 3 != 1)) {
            cout << "Yes" << endl;
            for (int i = 1; i <= n - m; i++)
              cout << 1 << ' ';
            cout << endl;
            return;
          }
        }
      }
      cout << "No" << endl;
    }
  }
}

namespace sub3 {
  void solve() {
    int n, m; cin >> n >> m;
    vector<int> a(n), b(m);
    int res = 0;
    for (int &i : a) cin >> i, res ^= i;
    for (int &i : b) cin >> i, res ^= i;
    if (res != 0 || (m - n) % 3) {
      cout << "No" << endl;
    } else {
      for (int i = 0, j = 0; j < m; j++) {
        if (i >= n) {
          cout << "No" << endl;
          return;
        }
        int pos = i;
        int w = a[i];
        while ((w != b[j] || (i - pos + 1) % 3 != 1) && i + 1 < n) {
          w ^= a[++i];
        }
        if (j != m - 1 && i >= n || w != b[j]) {
          cout << "No" << endl;
          return;
        }
        i++;
      }
      cout << "Yes" << endl;
      for (int i = 1; i <= n - m; i++)
        cout << 1 << ' ';
      cout << endl;
    }
  }
}

void solve(int c) {
  if (c <= 2) bf::solve();
  else if (c <= 3) sub1::solve();
  else if (c <= 5) sub2::solve();
  else sub3::solve();
}

signed main() {
  ios::sync_with_stdio(0), cin.tie(0);

  freopen("night.in", "r", stdin), freopen("night.out", "w", stdout);
  int c, T; cin >> c >> T; while (T--) solve(c);
  return 0;
}