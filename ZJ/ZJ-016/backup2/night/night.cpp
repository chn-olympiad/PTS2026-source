#include <bits/stdc++.h>

using namespace std;

#define il inline
#define fi first
#define se second
#define mkp make_pair
#define eb emplace_back
#define ssz(x) ((signed)((x).size()))
#define beg2ed(x) x.begin(), x.end()
#define For(i, j, k) for (int i = (j); i <= (k); i++)
#define ForDown(i, j, k) for (int i = (j); i >= (k); i--)

namespace {

using ll = long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

template <typename T> il void cmin(T &x, const T &y) { x = min(x, y); }
template <typename T> il void cmax(T &x, const T &y) { x = max(x, y); }

int tid, T, n, m, a[205], b[205];

void Main() {
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  cin >> tid >> T;
  while (T--) {
    cin >> n >> m;
    int sx = 0, sy = 0;
    For(i, 1, n) cin >> a[i], sx ^= a[i];
    For(i, 1, m) cin >> b[i], sy ^= b[i];
    if (sx != sy) {
      cout << "No\n";
      continue;
    }
    if (m == 1) {
      cout << "Yes\n";
      For(i, 1, n - m) cout << 1 << " \n"[i == n - m];
      continue;
    }
    if (n == m) {
      bool flg = 1;
      For(i, 1, n) flg &= a[i] == b[i];
      if (flg)
        cout << "Yes\n\n";
      else
        cout << "No\n";
      continue;
    }
    bool flg = 0;
    For(S, 0, (1 << (n - m)) - 1) {
      deque<int> tmp(a + 1, a + 1 + n);
      For(i, 0, n - m - 1) {
        if (S >> i & 1)
          tmp.emplace_back(tmp[0] ^ tmp[1]), tmp.pop_front(), tmp.pop_front();
        else
          tmp.emplace_front(tmp.end()[-2] ^ tmp.end()[-1]), tmp.pop_back(), tmp.pop_back();
      }
      bool ok = 1;
      For(i, 0, m - 1) if (tmp[i] != b[i + 1]) {
        ok = 0;
        break;
      }
      if (ok) {
        flg = 1;
        cout << "Yes\n";
        For(i, 0, n - m - 1) cout << 2 - (S >> i & 1) << " \n"[i == n - m - 1];
        break;
      }
    }
    if (!flg)
      cout << "No\n";
  }
}

}

int main() { return Main(), 0; }