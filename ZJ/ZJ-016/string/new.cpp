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
int dis[501 * 501 * 51 * 2], pre[501 * 501 * 51 * 2];
int que[501 * 501 * 51 * 2], L, R;

il int trans(int a, int b, int c, int d) {
  return a * 501 * 51 * 2 + b * 51 * 2 + c * 2 + d;
}

void Main() {
  cin >> c >> T;
  while (T--) {
    cin >> n >> K >> (char(&)[204])A[1];
    z[1] = 0;
    memset(to, 0, sizeof to);
    memset(val, 0, sizeof val);
    memset(pre, -1, sizeof pre);
    for (int i = 2, l = 1, r = 1; i <= n; i++) {
      z[i] = i > r ? 0 : min(r - i + 1, z[i - l + 1]);
      while (i + z[i] <= n && A[i + z[i]] == A[1 + z[i]])
        z[i]++;
      // if (i + z[i] - 1 >= r)
      //   l = i, r = i + z[i] - 1;
    }
    val[0].fi = A[1] == '1';
    For(i, 1, n - 1) {
      if (A[i + 1] == '1')
        val[i].fi++;
      val[i].se += i;
      For(j, 2, i) {
        if (z[j] == i - j + 1) {
          to[i] = i - j + 2;
          break;
        }
        if (A[min(i + 1, z[j] + 1)] == '1') {
          val[i].fi++;
          if (z[j] < i - j + 1)
            val[i].se += i - j + 1 - z[j];
        }
        val[i].se += min(z[j], i - j + 1); 
      }
    }
    For(w, 0, 1) {
      val[n + w].se += n - 1;
      A[n + 1] = '0' + w;
      For(j, 2, n) {
        if (z[j] == n - j + 1 && A[z[j] + 1] == '0' + w) {
          to[n + w] = n - j + 2;
          break;
        }
        if (A[min(n + 1, z[j] + 1)] == '1') {
          val[n + w].fi++;
          if (z[j] < n - j + 1)
            val[n + w].se += n - j + 1 - z[j];
        }
        val[n + w].se += min(z[j], n - j + 1);
      }
    }
    lft[0] = A[1] == '1';
    For(i, 1, n) {
      lft[i] = min(i, n - 1);
      For(j, 2, i) {
        // cerr << "? " << i << ' ' << j << ' ' << z[j] << ' ' << (j + z[j] - 1 >= i || A[1 + z[j]] == '1') << '\n';
        if (j + z[j] - 1 >= i || A[1 + z[j]] == '1')
          lft[i] += i - j + 1;
        else
          lft[i] += z[j];
      }
    }
    int pos = 0, c1 = 0, c2 = 0;
    string Ans = "00000000000000000000000001111101";
    for (char ch : Ans) {
      if (pos == n) {
        c1 += c2 + val[n + ch - '0'].fi + val[n + ch - '0'].se;
        c2 += val[n + ch - '0'].fi;
        pos = to[n + ch - '0'];
      } else if (ch == A[pos + 1]) {
        pos++, c1 += c2;
      } else {
        c1 += c2 + val[pos].fi + val[pos].se;
        c2 += val[pos].fi;
        pos = to[pos];
      }
    }
    c1 += lft[pos];
    cerr << c1 << ' ' << c2 << ' ' << pos << '\n';
  }
}

}

int main() { return Main(), 0; }