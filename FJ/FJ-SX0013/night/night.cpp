#include <bits/stdc++.h>
#define eb emplace_back
#define sz(x) int((x).size())
#define all(x) (x).begin(), (x).end()

using namespace std;
using LL = long long;

const int N = 250;

int c, T, n, m, a[N], b[N];
string s;

namespace Sub1 {
  void main() {
    for (int i = 0; i < (1 << (n - m)); i++) {
      deque<int> dq;
      for (int i = 1; i <= n; i++) dq.eb(a[i]);
      for (int j = 0; j < n - m; j++) {
        if (~i >> j & 1) {
          int x = dq.front(); dq.pop_front();
          int y = dq.front(); dq.pop_front();
          dq.eb(x ^ y);
        }
        else {
          int x = dq.back(); dq.pop_back();
          int y = dq.back(); dq.pop_back();
          dq.emplace_front(x ^ y);
        }
      }
      int cnt = 1;
      for (auto x : dq) {
        if (x == b[cnt]) {
          cnt++;
        }
        else {
          break;
        }
      }
      // if (i == 0) clog << 
      if (cnt == m + 1) {
        cout << "Yes\n";
        for (int j = 0; j < n - m; j++) {
          cout << 1 + (i >> j & 1) << ' ';
        }
        cout << '\n';
        return ;
      }
    }
    cout << "No\n";
  }
}

namespace Sub2 {
  void main() {
    int n = 9, m = 2;
    vector<pair<vector<int>, vector<int>>> vc;
    for (int i = 0; i < (1 << (n - m)); i++) {
      deque<vector<int>> dq;
      for (int i = 1; i <= n; i++) dq.eb(vector<int>{i});
      for (int j = 0; j < n - m; j++) {
        if (~i >> j & 1) {
          auto x = dq.front(); dq.pop_front();
          auto y = dq.front(); dq.pop_front();
          for (auto z : y) x.eb(z);
          dq.eb(x);
        }
        else {
          auto x = dq.back(); dq.pop_back();
          auto y = dq.back(); dq.pop_back();
          for (auto z : y) x.eb(z);
          dq.emplace_front(x);
        }
      }
      auto x = *dq.begin(), y = *prev(dq.end());
      sort(all(x)), sort(all(y));
      vc.eb(make_pair(x, y));
      // cout << '\n';
    }
    sort(all(vc));
    vc.erase(unique(all(vc)), vc.end());
    clog << sz(vc) << "!\n";
    for (auto [x, y] : vc) {
      for (auto z : x) cout << z << ' ';
      cout << '\n';
      for (auto z : y) cout << z << ' ';
      cout << '\n';
      cout << '\n';
    }
    // cout << "No\n";
  }
}

namespace FloatingMoon {
  void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
      cin >> a[i];
    }
    for (int i = 1; i <= m; i++) {
      cin >> b[i];
    }
    if (c <= 2) {
      Sub1::main();
      return ;
    }
    else if (c <= 3) {
      for (int i = 1; i <= n; i++) {
        b[1] ^= a[i];
      }
      if (b[1]) {
        cout << "No\n";
      }
      else {
        cout << "Yes\n";
        for (int i = 1; i <= n - m; i++) {
          cout << 1 << ' ';
        }
        cout << '\n';
      }
    }
    else if (c <= 6) {
      Sub2::main();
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
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  cin.tie(0)->sync_with_stdio(0);
  FloatingMoon::main();
}