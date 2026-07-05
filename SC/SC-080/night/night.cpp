#include <bits/stdc++.h>
using namespace std;

const int N = 250;
int n, m, a[N + 1], b[N + 1], c[N + 1];

bool check() {
  deque<int> q;
  for (int i = 1; i <= n; i++) {
    q.push_back(a[i]);
  }
  for (int i = 1; i <= n - m; i++) {
    if (c[i] == 1) {
      int x = q.front();
      q.pop_front();
      x ^= q.front();
      q.pop_front();
      q.push_back(x);
    }
    else {
      int x = q.back();
      q.pop_back();
      x ^= q.back();
      q.pop_back();
      q.push_front(x);
    }
  }
  for (int i = 1; i <= m; i++) {
    if (q[i - 1] != b[i]) {
      return 0;
    }
  }
  return 1;
}

int main() {
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  ios::sync_with_stdio(0);
  cin.tie(0);
  int _t;
  cin >> _t >> _t;
  while (_t--) {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
      cin >> a[i];
    }
    for (int i = 1; i <= m; i++) {
      cin >> b[i];
    }
    if (m == 1) {
      int x = 0;
      for (int i = 1; i <= n; i++) {
        x ^= a[i];
      }
      if (x == b[1]) {
        cout << "Yes\n";
        for (int i = 1; i < n; i++) {
          cout << "1 ";
        }
        cout << "\n";
      }
      else {
        cout << "No\n";
      }
      continue;
    }
    bool flg = 0;
    for (int i = 0; i < 1 << n - m; i++) {
      for (int j = 1; j <= n - m; j++) {
        c[j] = (i >> j - 1 & 1) + 1;
      }
      if (check()) {
        flg = 1;
        cout << "Yes\n";
        for (int j = 1; j <= n - m; j++) {
          cout << c[j] << " ";
        }
        cout << "\n";
        break;
      }
    }
    if (!flg) {
      cout << "No\n";
    }
  }
  return 0;
}