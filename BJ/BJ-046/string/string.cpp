#include <bits/stdc++.h>
using namespace std;
using u32 = unsigned;
using i64 = long long;
using u64 = unsigned long long;
#define sz(x) ((int)(x).size())
#define tick (clock() * 1000 / CLOCKS_PER_SEC)
mt19937_64 MT(chrono::system_clock::now().time_since_epoch().count());
inline i64 MTin(i64 l, i64 r) { return l + (i64)(MT() % (u64)(r - l + 1)); }

namespace TTA {
  int n, k;
  string s;
  inline void solve() {
    cin >> n >> k >> s;
    for (int len = n; len <= 15; len++) {
      for (int i = 0; i <= len - n; i++) {
        int j = len - n - i;
        for (int S = 0; S < (1 << i); S++) {
          for (int T = 0; T < (1 << j); T++) {
            string t = "";
            for (int u = 0; u < i; u++) t += "01"[S >> u & 1];
            t += s;
            for (int u = 0; u < j; u++) t += "01"[T >> u & 1];
            
            int cnt = 0;
            for (int u = 0; u < len; u++)
              for (int v = u; v < len; v++)
                if (t.substr(u, v - u + 1) < s) cnt++;
            
            if (cnt == k) {
              cout << t << "\n";
              return;
            }
          }
        }
      }
    }
    cout << "Impossible\n";
  }
}

int main() {
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int cid, T;
  cin >> cid >> T;
  while (T--) TTA::solve();
  return 0;
}
// g++ string.cpp -std=gnu++14 -O2 -static
