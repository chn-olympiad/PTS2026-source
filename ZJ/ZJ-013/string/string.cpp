#include <bits/stdc++.h>

using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;

int c;

constexpr int inf = 1E9;

void solve() {
  int n, k;
  std::cin >> n >> k;

  std::vector<int> a(n);
  for (int i = 0; i < n; i++) {
    char c;
    std::cin >> c;
    a[i] = c - '0';
  }

  if (c >= 1 && c <= 3) {
    for (int N = 1; N <= 15; N++) {
      for (int s = 0; s < (1 << N); s++) {
        bool ok = false;
        int ans = 0;
        for (int i = 0; i < N; i++) {
          int j = 0;
          while (j < n && i + j < N && (s >> i + j & 1) == a[j]) {
            j++;
          }
          if (j == n) {
            ans += j - 1;
            ok = true;
            continue;
          }
          if (i + j == N || (s >> i + j & 1) < a[j]) {
            ans += N - i;
          } else {
            ans += j;
          }
        }
        if (ok && ans == k) {
          for (int i = 0; i < N; i++) {
            std::cout << (s >> i & 1);
          }
          std::cout << "\n";
          return;
        }
      }
    }
    std::cout << "Impossible\n";
  } else if (c >= 4 && c <= 6) {
    int d = n * (n + 1) / 2 - 1;
    if (d > k || n == 1) {
      std::cout << "Impossible\n";
      return;
    }
    int j = 0;
    std::vector<int> c;
    for (int i = 1; ; i++) {
      j += std::min(i, n - 1);
      if (j > k) {
        break;
      }
      c.push_back(j);
    }
    std::vector<int> f(k + 1, inf), g(k + 1);
    for (int j = n - 1; j < c.size(); j++) {
      f[c[j]] = j + 1;
      g[c[j]] = j;
    }
    for (int j = 0; j < c.size(); j++) {
      for (int i = c[j]; i <= k; i++) {
        if (f[i] > f[i - c[j]] + j + 2) {
          f[i] = f[i - c[j]] + j + 2;
          g[i] = j;
        }
      }
    }
    std::string s;
    int x = k;
    while (x != 0) {
      s += std::string(g[x] + 1, '0');
      s += "1";
      x -= c[g[x]];
    }
    s.pop_back();
    std::cout << s << "\n";
  }
}

int main() {
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int t;
  std::cin >> c >> t;

  while (t--) {
    solve();
  }

  return 0;
}