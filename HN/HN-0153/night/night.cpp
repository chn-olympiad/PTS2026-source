#include <bits/stdc++.h>
using namespace std;
using LL = long long;
const int N = 255;
int c, t, n, m, a[N], b[N], v[N];
void W1() {
  for (int i = 0; i < (1 << n - m); i++) {
    deque<int> q;
    for (int j = 1; j <= n; j++) q.push_back(a[j]);
    for (int j = 0; j < n - m; j++) {
      if ((i >> j) & 1) {
        int x = q.back();
        q.pop_back(), x ^= q.back(), q.pop_back(), q.push_front(x);
      } else {
        int x = q.front();
        q.pop_front(), x ^= q.front(), q.pop_front(), q.push_back(x);
      }
    }
    bool f = 1;
    for (int j = 1; j <= m && f; j++) {
      f &= b[j] == q.front(), q.pop_front();
    }
    if (f) {
      cout << "Yes\n";
      for (int j = 0; j < n - m; j++) {
        cout << (((i >> j) & 1) + 1) << " ";
      }
      cout << "\n";
      return;
    }
  }
  cout << "No\n";
}
void W2() {
  for (int i = 3; i <= n; i += 3) {
    for (int j = 1; j <= n; j++) {
      if (!(j % 3)) continue;
      if (j <= i) {
        if ((v[i] ^ v[i - j]) == b[1]) {
          cout << "Yes\n" << i << " " << j << "\n";
          deque<int> q;
          for (int k = 1; k <= n; k++) q.push_back(k);
          for (int k = 1; k < n - j; k++) {
            int x = q.back();
            q.pop_back();
            if (x != i && q.back() != i) {
              q.pop_back(), q.push_front(0);
              cout << "2 ";
            } else {
              q.push_back(x);
              q.pop_front(), q.pop_front(), q.push_back(0);
              cout << "1 ";
            }
          }
          for (int k = 1; k < j; k++) {
            if (q.back()) {
              q.pop_back(), q.pop_back(), q.push_front(n + 1);
              cout << "2 ";
            } else {
              q.pop_front(), q.pop_front(), q.push_back(n + 1);
              cout << "1 ";
            }
          }
          cout << "\n";
          return;
        }
      } else {
        if ((v[n - (j - i)] ^ v[i] ^ v[n]) == b[1]) {
          cout << "Yes\n";
          deque<int> q;
          for (int k = 1; k <= n; k++) q.push_back(k);
          for (int k = 1; k < j; k++) {
            int x = q.back();
            q.pop_back();
            if ((x <= i || x > n - (j - i)) && (q.back() <= i || q.back() > n - (j - i))) {
              q.pop_back(), q.push_front(0);
              cout << "2 ";
            } else {
              q.push_back(x);
              q.pop_front(), q.pop_front(), q.push_back(0);
              cout << "1 ";
            }
          }
          for (int k = 1; k < n - j; k++) {
            if (q.back()) {
              q.pop_back(), q.pop_back(), q.push_front(n + 1);
              cout << "2 ";
            } else {
              q.pop_front(), q.pop_front(), q.push_back(n + 1);
              cout << "1 ";
            }
          }
          cout << "\n";
          return;
        }
      }
    }
  }
  cout << "No\n";
}
int main() {
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  cin.tie(0)->sync_with_stdio(0);
  for (cin >> c >> t; t; t--) {
    cin >> n >> m, a[0] = 0;
    for (int i = 1; i <= n; i++) {
      cin >> a[i], a[0] ^= a[i], v[i] = v[i - 1] ^ a[i];
    }
    for (int i = 1; i <= m; i++) cin >> b[i], a[0] ^= b[i];
    if (a[0]) {
      cout << "No\n";
      continue;
    }
    if (c >= 1 && c <= 2) W1();
    else if (c == 3) {
      cout << "Yes\n";
      for (int i = 1; i <= n - m; i++) cout << "1 ";
      cout << "\n";
    } else if (c >= 5 && c <= 6) W2();
  }
  return 0;
}
/*
0 1
6 2
1 2 3 4 5 6
6 1
*/