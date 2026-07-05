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

int c, T, n, K, z[205], to[205], lft[205];
pii val[205];
char A[205];

il int trans(int a, int b, int c, int d) {
  return a * 501 * 51 * 2 + b * 51 * 2 + c * 2 + d;
}

void Main() {
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  cin >> c >> T;
  while (T--) {
    cin >> n >> K >> (char(&)[204])A[1];
    bool ok = 0;
    [&]() {
      For(l, n, 15) For(S, 0, (1 << l) - 1) {
        string tmp = "";
        For(i, 0, l - 1) 
          tmp += char((S >> i & 1) + '0');
        int qwq = 0;
        bool flg = 0;
        For(i, 0, l - 1) {
          string ovo = "";
          For(j, l, n - 1) {
            ovo += tmp[j];
            qwq += ovo < A;
            flg |= ovo == A;
            cerr << ovo << '\n';
          }
        }
        if (flg && qwq == K) {
          cout << tmp << '\n';
          ok = 1;
          return;
        }
      }
    }();
    if (!ok)
      cout << "Impossible\n";
  }
}

}

int main() { return Main(), 0; }