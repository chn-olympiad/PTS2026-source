#include <bits/stdc++.h>
#include "perm.h"
#define man main
#define eb emplace_back
#define pii pair <int, int>
#define rep(i, l, r) for (int i (l); i <= (r); ++ i)
#define rrp(i, l, r) for (int i (r); i >= (l); -- i)
using namespace std;
constexpr int N = 3e4 + 5, P = 998244353;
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
void init (int c, int t) {

}
vector <int> vec[N];
bool vis[N];
vector <int> perm (int n) {
  memset (vis, 0, sizeof vis);
  int las (n), tmp;
  vector <int> ans (n);
  tmp = -1;
  rep (i, 0, n - 1) {
    int v = 0;
    if (i < n - 1) v = query (i + 1, n - 1);
    if (v < las) {
      rep (j, tmp + 1, i - 1) vec[las].eb (j);
      vis[v] = 1;
      ans[i] = v, las = v; tmp = i;
      if (! v) break;
    }
  }
  int zr = tmp;
  las = n, tmp = n;
  rrp (i, zr + 1, n - 1) {
    int v = 0;
    if (i > 0) v = query (0, i - 1);
    if (v < las) {
      rep (j, i + 1, tmp - 1) vec[las].eb (j);
      vis[v] = 1;
      ans[i] = v, las = v, tmp = i;
    }
  }
  rep (i, zr + 1, tmp - 1) vec[las].eb (i);
  int p (n - 1);
  while (p >= 0 && vis[p]) -- p;
  rrp (i, 0, n - 1) {
    for (auto j : vec[i]) {
      ans[j] = p;
      vis[p] = 1;
      while (p >= 0 && vis[p]) -- p;
    } vec[i].clear ();
  }
  return ans;
}