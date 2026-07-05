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

namespace sub2 {
  int n, m;
  char s[N];
  int f[2005][2];
  int tr[2005][2];
  vector <char> ans;
  void main () {
    n = rd (), m = rd ();
    scanf ("%s", s + 1);
    f[0][0] = -1; f[0][1] = 1e9;
    rep (i, 1, m) {
      f[i][0] = f[i][1] = 1e9;
      rep (j, 1, m) {
        rep (o, 0, 1) {
          int l = min (j, n - 1);
          int v = l * (l + 1) / 2 + (j - l) * (n - 1);
          if (v > i) break;
          if (f[i - v][o] + j + 1 < f[i][o | (j >= n)]) {
            f[i][o | (j >= n)] = f[i - v][o] + j + 1;
            tr[i][o | (j >= n)] = j;
          }
          if (f[i - v][o] + j + 1 < f[i][o]) {
            f[i][o] = f[i - v][o] + j + 1;
            tr[i][o] = j;
          }
        }
      }
    }
    if (f[m][1] < 1000000) {
      int now (m), tn (1);
      ans.clear ();
      while (now) {
        int j = tr[now][tn];
        int l = min (j, n - 1);
        int v = l * (l + 1) / 2 + (j - l) * (n - 1);
        if (j >= n) tn = 0;
        int nxt = now - v; now = nxt;
        while (j --) ans.eb ('0'); if (nxt) ans.eb ('1');
      }
      for (auto p : ans) putchar (p); puts ("");
    } else puts ("Impossible");
  }
}
namespace sub3 {
  int n, m;
  char s[N];
  bool f[2005][2005][2][2];
  int pre[2005][2005][2][2];
  bool tp[2005][2005][2][2];
  vector <char> ans;
  void main () {
    memset (f, 0, sizeof f);
    n = rd (), m = rd ();
    scanf ("%s", s + 1);
    f[0][0][0][0] = 1;
    rep (i, 1, m) {
      rep (j, 0, m) {
        rep (o, 0, 1) {
          if (j >= i) {
            if (f[i - 1][j - i][0][o]) {
              pre[i][j][0][o] = 0;
              f[i][j][0][o] = 1;
              tp[i][j][0][o] = 0;
            }
            if (f[i - 1][j - i][1][o]) {
              pre[i][j][0][o] = 0;
              f[i][j][0][o] = 1;
              tp[i][j][0][o] = 1;
            }
          }
          if (j >= n - 1) {
            if (i >= n) {
              int sum = n - 1 + (i - n) * (n - 1) + n * (n - 1) / 2;
              if (j >= sum && f[i - n][j - sum][0][o]) {
                rep (k, 0, 1) {
                  pre[i][j][1][k] = n;
                  f[i][j][1][k] = 1;
                  tp[i][j][1][k] = 0;
                }
              }
              if (f[i - 1][j - n + 1][1][o]) {
                rep (k, 0, 1) {
                  pre[i][j][1][k] = 1;
                  f[i][j][1][k] = 1;
                  tp[i][j][1][k] = 1;
                }
              }
            }
          }
        }
      }
      rep (o, 0, 1) {
        if (f[i][m][o][1]) {
          int ni (i), nj (m), nk (o), no (1);
          while (ni) {
            int t = pre[ni][nj][nk][no];
            if (! t) {
              putchar ('0');
              nk = tp[ni][nj][nk][no];
              nj -= ni; -- ni;
            }
            else {
              rep (j, 1, t) putchar ('1');
              if (t == n) {
                nj -= n - 1 + (ni - n) * (n - 1) + n * (n - 1) / 2;
                ni -= n;
                nk = 0, no = 0;
              } else {
                nj -= n - 1, -- ni, nk = 1, no = 0;
              }
            }
          }
          puts (""); return ;
        }
      }
    }
    puts ("Impossible");
  }
}
namespace sub1 {
  int n, k;
  char s[20], t[20];
  void main () {
    n = rd (), k = rd ();
    scanf ("%s", s);
    rep (len, n, 15) {
      rep (i, 0, (1 << len) - 1) {
        rep (j, 0, len - 1) t[j] = 48 + (i >> j & 1);
        int sum (0);
        bool fl (0);
        rep (l, 0, len - 1) {
          rep (r, l, len - 1) {
            if (r - l + 1 == n + 1) break;
            if (t[r] > s[r - l]) break;
            if (t[r] < s[r - l]) {
              sum += len - r; break;
            }
            if (r - l + 1 < n) ++ sum;
            if (r - l + 1 == n) fl = 1;
          }
        }
        if (sum == k && fl) {
          rep (i, 0, len - 1) putchar (t[i]);
          puts ("");
          return ;
        }
      }
    } puts ("Impossible");
  }
}
int32_t main () {
  freopen ("string.in", "r", stdin);
  freopen ("string.out", "w", stdout);
  int c (rd ());
  if (c <= 3 || c >= 13) {
    for (int T (rd ()); T; -- T) sub1::main ();
  } else {
    if (c <= 6) {
      for (int T (rd ()); T; -- T) sub2::main ();
    } else {
      for (int T (rd ()); T; -- T) sub3::main ();
    }
  }
  // for (int T (rd ()); T; -- T) solve ();
  // cerr << 1.0 * clock () / CLOCKS_PER_SEC << endl;
}