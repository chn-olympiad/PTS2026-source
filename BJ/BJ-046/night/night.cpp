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
  constexpr int N = 255;
  int n, m, a[N], b[N];
  int tmp[3 * N];
  inline void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= m; i++) cin >> b[i];
    for (int S = 0; S < (1 << (n - m)); S++) {
      int l = n, r = n - 1;
      for (int i = 1; i <= n; i++) tmp[++r] = a[i];
      for (int i = 0; i < n - m; i++) {
        if (S >> i & 1) tmp[++r] = tmp[l] ^ tmp[l + 1], l += 2;
        else            tmp[--l] = tmp[r] ^ tmp[r - 1], r -= 2;
      }
      int ok = 1;
      for (int i = 1; i <= m; i++)
        if (tmp[l + i - 1] != b[i]) { ok = 0; break; }
      if (ok) {
        cout << "Yes\n";
        for (int i = 0; i < n - m; i++) cout << ((S >> i & 1) ? 1 : 2) << " \n"[i == n - m - 1];
        return;
      }
    }
    cout << "No\n";
  }
}
namespace TT2 {
  constexpr int N = 255;
  int n, m, a[N], b[N];
  inline bool check(int l, int r) {
    vector<int> way;
    int x = l - 1, y = n - r;
    while (x >= 2 || y >= 2) {
      if (x >= 2) {
        way.emplace_back(1);
        x -= 2, y++;
      } else {
        way.emplace_back(2);
        y -= 2, x++;
      }
    }
    if (x) return false;
    x = r - l + 1, y = 0;
    while (x >= 2 || y >= 2) {
      if (x >= 2) {
        way.emplace_back(1);
        x -= 2, y++;
      } else {
        way.emplace_back(2);
        y -= 2, x++;
      }
    }
    if (y) return false;
    cout << "Yes\n";
    for (int i = 0; i < sz(way); i++) cout << way[i] << " \n"[i == sz(way) - 1];
    return true;
  }
  inline void solve() {
    cin >> n >> m;
    int sum = 0;
    for (int i = 1; i <= n; i++) cin >> a[i], sum ^= a[i];
    for (int i = 1; i <= m; i++) cin >> b[i], sum ^= b[i];
    if (sum) {
      cout << "No\n";
      return;
    }
    if (m != 2) {
      cout << "Yes\n";
      for (int i = 0; i < n - m; i++) cout << 1 << " \n"[i == n - m - 1];
      return;
    }
    for (int i = 1; i <= n; i++) {
      int cur = 0;
      for (int j = i; j <= n; j++) {
        cur ^= a[j];
        if (j - i + 1 < n && cur == b[1])
          if (check(i, j)) return;
      }
    }
    cout << "No\n";
  }
}

int main() {
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int cid, T;
  cin >> cid >> T;
  while (T--) {
    if (cid <= 2) TTA::solve();
    else TT2::solve();
  }
  return 0;
}
// g++ night.cpp -std=gnu++14 -O2 -static

// g++ checker.cpp -o checker -std=gnu++14 -O2 -static
