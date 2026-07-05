#include <bits/stdc++.h>
using namespace std;
using ll = long long;

constexpr int N = 200 + 5, M = 3000 + 5;
int n, k;
char a[N];

namespace subA {
  void solve() {
    cin >> n >> k;
    string s; cin >> s;
    for (int Len = n; Len <= 15; Len++) {
      for (int S = 0; S < 1 << Len; S++) {
        string b(Len, 0);
        for (int i = 0; i < Len; i++) {
          b[i] = (S >> i & 1) ? '1' : '0';
        }
        if (b.find(s) == string::npos) continue;
        int cnt = 0;
        for (int i = 0; i < Len; i++) {
          for (int j = i; j < Len; j++) {
            if (b.substr(i, j - i + 1) < s) {
              cnt++;
            }
          }
        }
        if (cnt == k) {
          cout << b << "\n";
          return;
        }
      }
    }
    cout << "Impossible\n";
  }
  void main() {
    int tests; cin >> tests;
    while (tests--) {
      solve();
    }
  }
}

namespace subB {
  int f[M], g[M], c[M];
  void solve() {
    cin >> n >> k;
    cin >> a + 1;
    if (k < n * (n + 1) / 2 - 1 || n == 1) {
      cout << "Impossible\n";
      return;
    }
    fill(f + 1, f + M, 1e9);
    int q = 0;
    for (q = 1; ; q++) {
      int u = min(n - 1, q);
      c[q] = u * (q + 1) - u * (u + 1) / 2;
      // cerr << q << " " << c[q] << "\n";
      if (c[q] > k) { q--; break; }
    }
    for (int i = 1; i <= k; i++) {
      g[i] = -1;
      for (int j = 1; j <= q && c[j] <= i; j++) {
        if (f[i - c[j]] + j + 1 < f[i]) {
          f[i] = f[i - c[j]] + j + 1;
          g[i] = j;
        }
      }
    }
    int ans = 1e9, it = -1;
    for (int i = n; ; i++) {
      int tot = (i + 1) * (n - 1) - n * (n - 1) / 2;
      if (tot > k) break;
      if (i + f[k - tot] < ans) {
        ans = i + f[k - tot];
        it = i;
      }
    }
    // cout << ans << "\n";
    int tot = (it + 1) * (n - 1) - n * (n - 1) / 2;
    string res = string(it, '0');
    for (int t = k - tot; t; ) {
      int q = g[t], b = c[q];
      res.push_back('1');
      for (int _ = 1; _ <= q; _++) {
        res.push_back('0');
      }
      t -= b;
    }
    cout << res << "\n";
    assert(res.size() == ans);
  }
  void main() {
    int tests; cin >> tests;
    while (tests--) {
      solve();
    }
  }
}
bool check(string a, string b, int k) {
  if (b.find(a) == string::npos) return false;
  int Len = b.size(), cnt = 0;
  for (int i = 0; i < Len; i++) {
    for (int j = i; j < Len; j++) {
      if (b.substr(i, j - i + 1) < a) {
        cnt++;
      }
    }
  }
  return cnt == k;
}
namespace subC {
  void solve() {
    cin >> n >> k;
    cin >> a + 1;
    if (k < n * (n + 1) / 2 - 1) {
      cout << "Impossible\n";
      return;
    }
    // cout << "?\n";
    for (int Len = n; ; Len++) {
      for (int B = n; B <= Len; B++) {
        for (int A = 0; A <= Len - B; A++) {
          int C = Len - A - B;
          int tot = 0;
          tot += A * (B + C) + A * (A + 1) / 2;
          tot += (n - 1) * (B + 1) - n * (n - 1) / 2;
          tot += (n - 1) * C + C * (C + 1) / 2;
          if (tot == k) {
            // string ans = string(A, '0');
            // ans = ans + string(B, '1');
            // ans = ans + string(C, '0');
            // assert(check(string(a + 1, a + n + 1), ans, k));
            cout << string(A, '0') << string(B, '1') << string(C, '0') << "\n";
            return;
          }
        }
      }
    }
  }
  void main() {
    int tests; cin >> tests;
    while (tests--) {
      solve();
    }
  }
}

int main() {
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  ios::sync_with_stdio(false);
  cin.tie(nullptr), cout.tie(nullptr);

  int task; cin >> task;
  if (1 <= task && task <= 3)
    return subA::main(), 0;
  if (4 <= task && task <= 6)
    return subB::main(), 0;
  if (7 <= task && task <= 9)
    return subC::main(), 0;
}
// g++ -o T string.cpp -O2 -std=c++14 -fsanitize=undefined,address