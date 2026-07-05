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

mt19937 rnd(random_device{}());

int c = 0, T = 10, a[25];

void Main() {
  cout << c << ' ' << T << '\n';
  while (T--) {
    int n = max<int>(rnd() % 16 + 1, 3), m = rnd() % (n - 2) + 3;
    cout << n << ' ' << m << '\n';
    For(i, 1, 3) a[i] = 1;
    For(i, 4, n) a[i] = rnd() & 6;
    // deque<int> tmp(a + 1, a + 1 + n);
    // int pos = 1;
    // For(i, 1, n - m) {
    //   if ()
    //     tmp.emplace_back(tmp[0] ^ tmp[1]), tmp.pop_front(), tmp.pop_front();
    //   else
    //     tmp.emplace_front(tmp.end()[-2] ^ tmp.end()[-1]), tmp.pop_back(), tmp.pop_back();
    // }
    For(i, 1, n) cout << a[i] << " \n"[i == n];
    // For(i, 0, m - 1) cout << tmp[i] << " \n"[i == m - 1];
    For(i, 1, 3) cout << 1 << ' ';
    For(i, 4, m) cout << (rnd() & 6) << ' ';
    cout << '\n';
  }
}

}

int main() { return Main(), 0; }