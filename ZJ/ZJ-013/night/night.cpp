#include <bits/stdc++.h>

using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;

int c;

void solve() {
  int n, m;
  std::cin >> n >> m;

  std::vector<int> a(n), b(m);
  for (int i = 0; i < n; i++) {
    std::cin >> a[i];
  }
  for (int i = 0; i < m; i++) {
    std::cin >> b[i];
  }

  if (m == 1) {
    int sum = 0;
    for (int i = 0; i < n; i++) {
      sum ^= a[i];
    }
    if (sum == b[0]) {
      std::cout << "Yes\n";
      for (int i = 0; i < n - m; i++) {
        std::cout << 1 << " \n"[i == n - m - 1];
      }
    } else {
      std::cout << "No\n";
    }
    return;
  }

  if (c >= 1 && c <= 2) {
    for (int s = 0; s < (1 << n - m); s++) {
      std::deque<int> q;
      for (int i = 0; i < n; i++) {
        q.push_back(a[i]);
      }
      for (int i = 0; i < n - m; i++) {
        if (!(s >> i & 1)) {
          int x = q.front();
          q.pop_front();
          int y = q.front();
          q.pop_front();
          q.push_back(x ^ y);
        } else {
          int x = q.back();
          q.pop_back();
          int y = q.back();
          q.pop_back();
          q.push_front(x ^ y);
        }
      }
      bool ok = true;
      for (int i = 0; i < m; i++) {
        int x = q.front();
        q.pop_front();
        if (b[i] != x) {
          ok = false;
          break;
        }
      }
      if (ok) {
        std::cout << "Yes\n";
        for (int i = 0; i < n - m; i++) {
          std::cout << (s >> i & 1) + 1 << " \n"[i == n - m - 1];
        }
        return;
      }
    }
    std::cout << "No\n";
  }
}

int main() {
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int t;
  std::cin >> c >> t;

  while (t--) {
    solve();
  }

  return 0;
}