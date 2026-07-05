#include <bits/stdc++.h>
#define LL long long

using namespace std;

const int N = 5e3 + 5, mod = 998244353;

LL c, t, n, ans, sum1, sum2, zs;
struct edge {
  int x, y, f;
} e[N];

LL qpow (LL x, LL y) {
  LL ret = 1;
  for (; y; y >>= 1) {
    if (y & 1) {
      (ret *= x) %= mod;
    }
    (x *= x) %= mod;
  }
  return ret;
}

int dfs (int x, int fa, int sum) {
  sum1 += sum;
  LL s = 0, ss = 0;
  for (int i = 1; i < n; i++) {
    if (e[i].x != x && e[i].y != x) continue;
    if (e[i].y == x) swap(e[i].x, e[i].y);
    if (e[i].y == fa) continue;
    int tmp = dfs(e[i].y, x, sum + (e[i].f ^ 1));
    if (e[i].f && ss) {
      zs = 0;
      return 0;
    }
    if (!zs) return 0;
    s += tmp;
    if (e[i].f) ss = tmp;
  }
  if (s && !ss) {
    zs = 0;
    return 0;
  }
  if (ss) {
    sum2 *= ss;
    sum2 %= mod;
    sum2 *= qpow(s, mod - 2);
    sum2 %= mod;
  }
  return ss + 1;
}

int main () {
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  ios::sync_with_stdio(0), cin.tie(0);
  cin >> c;
  if (c < 5) {
    for (cin >> t; t--;) {
      cin >> n;
      for (int i = 1; i < n; i++) {
        cin >> e[i].x >> e[i].y;
      }
      ans = 0;
      for (int i = 0; i < (1 << n - 1); i++) {
        for (int j = 1; j < n; j++) {
          if (i & (1 << j - 1)) {
            e[j].f = 1;
          } else e[j].f = 0;
        }
        sum2 = 1;
        sum1 = 0;
        zs = 1;
        dfs(1, 0, 0);
        // cout << i << ' ' << sum1 << ' ' << sum2 << ' ' << zs << '\n';
        ans += sum1 * sum2 % mod * zs;
        ans %= mod;
      }
      cout << ans << '\n';
    }
  } else if (c == 6 || c == 7) {
    for (cin >> t; t--;) cout << "0\n";
    return 0;
  }
  return 0;
}