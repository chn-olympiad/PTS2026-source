#include <bits/stdc++.h>
#define rep(i, l, r) for (int i (l); i <= (r); ++ i)
#define rrp(i, l, r) for (int i (r); i >= (l); -- i)
#define pii pair <int, int>
#define eb emplace_back
using namespace std;
constexpr int N = 50 + 5, P = 998244853;
inline int rd () {
  int x (0), f (1);
  char ch = getchar ();
  while (! isdigit (ch)) {
    if (ch == '-') f = -1;
    ch = getchar ();
  }
  while (isdigit (ch)) {
    x = (x << 1) + (x << 3) + (ch ^ 48);
    ch = getchar ();
  }
  return x * f;
}
int qpow (int x, int y) {
  int ret (1);
  for (; y; y >>= 1, x = x * x % P) if (y & 1) ret = ret * x % P;
  return ret;
}
int n, m;
int a[N], b[N], ca[N];
void solve () {
  n = rd (), m = rd ();
  rep (i, 1, n) ca[i] = rd ();
  rep (i, 1, m) b[i] = rd ();
  rep (i, 0, (1 << n - m) - 1) {
    rep (i, 1, n) a[i] = ca[i];
    rep (j, 0, n - m - 1) {
      if (~ i >> j & 1) {
        int x = a[1] ^ a[2];
        rep (k, 1, n - j - 2) a[k] = a[k + 2];
        a[n - j - 1] = x;
      } else {
        int x = a[n - j] ^ a[n - j - 1];
        rrp (i, 2, n - j - 1) a[i] = a[i - 1];
        a[1] = x;
      }
    }
    bool fl (1);
    rep (i, 1, m) if (a[i] != b[i]) fl = 0;
    if (fl) {
      puts ("Yes");
      rep (j, 0, n - m - 1) cout << (i >> j & 1) + 1 << " "; puts ("");
      return ;
    }
  } puts ("No");
}
int32_t main () {
  freopen ("night.in", "r", stdin);
  freopen ("night.out", "w", stdout);
  rd ();
  for (int T (rd ()); T; -- T) solve ();
}