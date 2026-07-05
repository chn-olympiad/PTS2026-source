#include <bits/stdc++.h>

using namespace std;

const int kMaxN = 300;

int c, t, n, m, a[kMaxN], b[kMaxN], f, _a[3 * kMaxN];
vector<int> ans, e;

void S(int x) {
  if (f) {
    return ;
  }
  if (x > n - m) {
    int l = kMaxN, r = l + n - 1;
    for (int i = l; i <= r; i++) {
      _a[i] = a[i - l + 1];
    }
    for (int i : e) {
      if (i == 2) {
        r -= 2, l--;
        _a[l] = _a[r + 1] ^ _a[r + 2];
      } else {
        r++, l += 2;
        _a[r] = _a[l - 1] ^ _a[l - 2];
      }
    }
    for (int i = l; i <= r; i++) {
      if (_a[i] != b[i - l + 1]) {
        return ;
      }
    }
    f = 1, ans = e;
    return ;
  }
  e.push_back(1);
  S(x + 1);
  e.pop_back();
  e.push_back(2);
  S(x + 1);
  e.pop_back();
}

int main() {
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  for (cin >> c >> t; t--;) {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
      cin >> a[i];
    }
    for (int i = 1; i <= m; i++) {
      cin >> b[i];
    }
    if (m > 1) {
      f = 0;
      S(1);
      if (f) {
        cout << "Yes\n";
        for (int i : ans) {
          cout << i << " ";
        }
        cout << "\n";
      } else {
        cout << "No\n";
      }
    } else {
      int v = 0;
      for (int i = 1; i <= n; i++) {
        v ^= a[i];
      }
      if (v == b[1]) {
        cout << "Yes\n";
        for (int i = 1; i <= n - m; i++) {
          cout << "1 ";
        }
        cout << "\n";
      } else {
        cout << "No\n";
      }
    }
  }
  return 0;
}