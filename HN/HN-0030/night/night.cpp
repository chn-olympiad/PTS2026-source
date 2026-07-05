#include <bits/stdc++.h>
#define file_in(x) (freopen(#x".in", "r", stdin))
#define file_out(x) (freopen(#x".out", "w", stdout))
#define ll long long
#define vi vector
#define pb push_back
#define fi first
#define se second
#define mk make_pair

using namespace std;

char _c; bool _f; template <class T> void IN(T & x) {
  _f = x = 0; while (_c = getchar(), !isdigit(_c)) {if (_c == '-') _f = 1;}
  while (isdigit(_c)) {x = x * 10 + _c - '0', _c = getchar();} if (_f) x = -x;
}
template <class T> void _write(T x) {
  if (x < 0) return putchar('-'), _write(-x), void();
  if (x > 9) _write(x / 10);
  putchar('0' + (x % 10));
}
template <class T> void write_s(T x) {_write(x), putchar(' ');}
template <class T> void write(T x) {_write(x), putchar('\n');}
template <class first, class... rest> void write(first fir, rest... res) {
  write_s(fir), write(res...);
}
#define debug(...) (_debug(#__VA_ARGS__, __VA_ARGS__))
template <class T> void _debug(const char * format, T x) {
  cerr << format << " = " << x << endl;
}
template <class first, class... rest>
void _debug(const char * format, first fir, rest... res) {
  while (*format != ',') cerr << *format++;
  cerr << " = " << fir << ',', _debug(format + 1, res...);
}

bool START;

const int N = 1e5;

int cid, t_c, n, m, a[N], b[N];

namespace sub1 {
  bool flag = 0;
  int c[N], tot;
  void chk(int l, int r) {
    for (int i = l, j = 1; i <= r; ++i, ++j)
      if (a[i] != b[j]) return;
    flag = 1;
    puts("Yes");
    for (int i = 1; i <= tot; ++i) write_s(c[i]);
    cout << endl;
  }
  void dfs(int l, int r) {
    if (flag) return;
    if (r - l + 1 == m) return chk(l, r);
    int x = a[l], y = a[l + 1];
    c[++tot] = 1, a[r + 1] = x ^ y, dfs(l + 2, r + 1), a[l] = x, a[l + 1] = y;
    x = a[r - 1], y = a[r];
    c[tot] = 2, a[l - 1] = x ^ y, dfs(l - 1, r - 2), a[r - 1] = x, a[r] = y;
    tot--;
  }
  void sol() {
    for (int i = 1; i <= n; ++i) a[i + n] = a[i];
    flag = 0, dfs(n + 1, 2 * n);
    if (!flag) puts("No");
  }
}

namespace sub2 {
  void sol() {
    int x = 0;
    for (int i = 1; i <= n; ++i) x ^= a[i];
    if (x == b[1]) {
      puts("Yes");
      for (int i = 1; i < n; ++i) write_s(1);
      cout << endl;
    }
    else puts("No");
  }
}

namespace sub3 {
  int w[31];
  void ins(int x) {
    for (int i = 29; i >= 0; --i)
      if ((x >> i) & 1) {
	if (w[i]) x ^= w[i];
	else {
	  w[i] = x; return;
	}
      }
  }
  bool chk(int x) {
    for (int i = 29; i >= 0; --i)
      if ((x >> i) & 1) x ^= w[i];
    return x == 0;
  }
  void sol() {
    memset(w, 0, sizeof w);
    for (int i = 1; i <= n; ++i) ins(a[i]);
    int s = 0;
    for (int i = 1; i <= n; ++i) s ^= a[i];
    if (s == (b[1] ^ b[2]) && chk(b[1])) {
      puts("Yes");
      for (int i = 1; i <= n - m; ++i) write_s(1);
      cout << endl;
    }
    else puts("No");
  }
}

bool END;

signed main() {
  file_in(night), file_out(night);
  IN(cid), IN(t_c);
  while (t_c--) {
    IN(n), IN(m);
    for (int i = 1; i <= n; ++i) IN(a[i]);
    for (int i = 1; i <= m; ++i) IN(b[i]);
    if (cid <= 2) sub1 :: sol();
    if (cid == 3) sub2 :: sol();
  }
  return 0;
}
