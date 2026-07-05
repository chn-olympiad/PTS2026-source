#include <bits/stdc++.h>
using namespace std;
#ifdef LOCAL
#define debug(...) fprintf(stderr, ##__VA_ARGS__)
#else
#define debug(...) void(0)
#define endl "\n"
#endif
using LL = long long;
constexpr int N = 260;
int cid, n, m;
int mian() {
  cin >> n >> m;
  vector<int> a(n), b(m);
  for (int i = 0; i < n; i++) cin >> a[i];
  for (int j = 0; j < m; j++) cin >> b[j];
  if (a == b) return cout << "Yes" << endl << endl, 0;
  if (a.size() == b.size()) return cout << "No" << endl, 0;
  if (m == 1) {
    int tmp = 0;
    for (int i = 0; i < n; i++) tmp ^= a[i];
    if (tmp == b[0]) {
      cout << "Yes" << endl;
      for (int i = 0; i < n - m; i++) cout << 1 << " ";
      cout << endl;
    } else {
      cout << "No" << endl;
    }
    return 0;
  }
  if (n - m <= 16) {
    for (int S = 0; S < 1 << (n - m); S++) {
      deque<int> q(a.begin(), a.end());
      for (int i = 0; i < n - m; i++) {
        if (S >> i & 1) {
          int x = q.front(); q.pop_front();
          int y = q.front(); q.pop_front();
          q.push_back(x ^ y);
        } else {
          int x = q.back(); q.pop_back();
          int y = q.back(); q.pop_back();
          q.push_front(x ^ y);
        }
      }
      if (vector<int>(q.begin(), q.end()) == b) {
        cout << "Yes" << endl;
        for (int i = 0; i < n - m; i++) {
          cout << (S >> i & 1 ? 1 : 2) << " ";
        }
        cout << endl;
        return 0;
      }
    }
    cout << "No" << endl;
    return 0;
  }
  cout << "No" << endl;
  return 0;
}
int main() {
#ifndef LOCAL
  cin.tie(nullptr)->sync_with_stdio(false);
#ifndef NF
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
#endif
#endif
  int t;
  cin >> cid >> t;
  while (t--) mian();
  return 0;
}

