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

int tid, T, n, m, a[255], b[255], pre[255];
bool f[255][55][3];

void Main() {
  cin >> tid >> T;
  while (T--) {
    cin >> n >> m;
    int sx = 0, sy = 0;
    For(i, 1, n) cin >> a[i], sx ^= a[i], pre[i] = pre[i - 1] ^ a[i];
    For(i, 1, m) cin >> b[i], sy ^= b[i];
    if (sx != sy) {
      cout << "No\n";
      continue;
    }
    if (m == 3) {
      // cout << (n % 3 == 0 ? "Yes" : "No") << '\n';
      cout << ("Yes") << '\n';
      continue;
    }
    memset(f, 0, (n + 2) * sizeof(f[0]));
    f[n + 1][m + 1][1] = 1;
    ForDown(i, n, 4) {
      For(j, 4, m) {
        For(k, i, n) if ((pre[k] ^ pre[i - 1]) == b[j]) {
          /* if ((k - i + 1) % 3 == 2) {
            f[i][j][0] |= f[k + 1][j + 1][0];
          } else */ 
          if (k == i) {
            f[i][j][2] |= /* f[k + 1][j + 1][0] |  */f[k + 1][j + 1][1] | f[k + 1][j + 1][2];
          } else if ((k - i + 1) % 3 == 1) {
            f[i][j][1] |= /* f[k + 1][j + 1][0] |  */f[k + 1][j + 1][1];
          }
        }
      }
    }
    if (f[4][4][0] || f[4][4][1] || f[4][4][2])
      cout << "Yes\n";
    else
      cout << "No\n";
  }
}

}

int main() { return Main(), 0; }