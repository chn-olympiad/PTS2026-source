#include <bits/stdc++.h>
using namespace std;
using ll = long long;

constexpr int N = 250 + 5;
int n, m, a[N], b[N];

namespace Brute {
  void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
      cin >> a[i];
    }
    for (int i = 1; i <= m; i++) {
      cin >> b[i];
    }
    for (int s = 0; s < (1 << n - m); s++) {
      deque<int> q;
      for (int i = 1; i <= n; i++) {
        q.push_back(a[i]);
      }
      for (int i = 0; i < n - m; i++) {
        int p = s >> i & 1;
        if (p == 0) {
          int A = q.front(); q.pop_front();
          int B = q.front(); q.pop_front();
          q.push_back(A ^ B);
        } else {
          int A = q.back(); q.pop_back();
          int B = q.back(); q.pop_back();
          q.push_front(A ^ B);
        }
      }
      bool ok = true;
      for (int i = 1; i <= m; i++) {
        int x = q.front(); q.pop_front();
        ok &= x == b[i];
      }
      if (ok) {
        cout << "Yes\n";
        for (int i = 0; i < n - m; i++) {
          cout << (s >> i & 1) + 1 << " \n"[i == n - m - 1];
        }
        return;
      }
    }
    cout << "No\n";
  }
  void main() {
    int tests; cin >> tests;
    while (tests--) {
      solve();
    }
  }
}

namespace M1 {
  void solve() {
    cin >> n >> m;
    int X = 0;
    for (int i = 1; i <= n; i++) {
      cin >> a[i];
      X ^= a[i];
    }
    for (int i = 1; i <= m; i++) {
      cin >> b[i];
    }
    if (X == b[1]) {
      cout << "Yes\n";
      for (int i = 1; i <= n - m; i++) {
        cout << 1 << " \n"[i == n - m];
      }
    } else {
      cout << "No\n";
    }
  }
  void main() {
    int tests; cin >> tests;
    while (tests--) {
      solve();
    }
  }
}
namespace M2 {
  int c[N];
  void solve() {
    cin >> n >> m;
    int S = 0;
    for (int i = 1; i <= n; i++) {
      cin >> a[i];
      S ^= a[i];
    }
    for (int j = 1; j <= m; j++) {
      cin >> b[j];
    }
    if (m == 1) {
      if (S == b[1]) {
        cout << "Yes\n";
        for (int i = 1; i <= n - m; i++) {
          cout << 1 << " \n"[i == n - m];
        }
      } else {
        cout << "No\n";
      }
      return;
    }
    for (int l = 1; l <= n; l++) {
      int X = 0;
      for (int r = l; r <= n; r++) {
        X ^= a[r];
        if (X != b[1] && X != b[2]) continue;
        deque<int> q;
        vector<int> seq;
        for (int i = 1; i <= n; i++) {
          q.push_back(l <= i && i <= r);
        }
        bool ok = true;
        while (q.size() > 2) {
          int x = q.front(); q.pop_front();
          int y = q.front(); q.pop_front();
          if (x == y) {
            q.push_back(x), seq.push_back(1);
            continue;
          }
          q.push_front(y), q.push_front(x);
          x = q.back(), q.pop_back();
          y = q.back(), q.pop_back();
          if (x == y) {
            q.push_front(x), seq.push_back(2);
            continue;
          }
          ok = false; break;
        }
        if (ok) {
          if (q.front() == 1 && X == b[1] && (S ^ X) == b[2]) {
            cout << "Yes\n";
            for (int i = 0; i < n - m; i++) {
              cout << seq[i] << " \n"[i == n - m - 1];
            }
            return;
          }
          if (q.front() == 0 && X == b[2] && (S ^ X) == b[1]) {
            cout << "Yes\n";
            for (int i = 0; i < n - m; i++) {
              cout << seq[i] << " \n"[i == n - m - 1];
            }
            return;
          }
        }
      }
    }
    cout << "No\n";
  }
  void main() {
    int tests; cin >> tests;
    while (tests--) {
      solve();
    }
  }
}
namespace subC {
  void solve() {
  }
  void main() {
    int tests; cin >> tests;
    while (tests--) {
      solve();
    }
  }
}

int main() {
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  ios::sync_with_stdio(false);
  cin.tie(nullptr), cout.tie(nullptr);

  int task; cin >> task;
  if (1 <= task && task <= 2)
    return Brute::main(), 0;
  if (task == 3)
    return M1::main(), 0;
  if (4 <= task && task <= 6)
    return M2::main(), 0;
  if (7 <= task && task <= 9)
    return subC::main(), 0;
}
// g++ -o T night.cpp -O2 -std=c++14 -fsanitize=undefined,address