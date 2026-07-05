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

const int N = 205, K = 2005;
const int inf = 1e9;

int cid, t_c, n, k;
char s[N];

namespace sub1 {
  int len, a[N], t[N];
  bool flag = 0;
  void chk() {
    bool fl = 0; int cnt = 0;
    for (int i = 1; i <= len; ++i) {
      int tp = 1, p;
      for (int j = 1; i + j - 1 <= len && j <= n; ++j) {
	if (a[j] < t[i + j - 1]) {p = j, tp = 0; break;}
	if (a[j] > t[i + j - 1]) {p = j, tp = 2; break;}
      }
      if (tp == 1 && len - i + 1 >= n) fl = 1;
      if (tp == 1) cnt += min(n - 1, len - i + 1);
      else if (tp == 0) cnt += p - 1;
      else cnt += len - i + 1;
      if (cnt > k) return;
    }
    if (cnt == k && fl) {
      flag = 1;
      for (int i = 1; i <= len; ++i) cout << t[i];
      cout << endl;
    }
  }
  void sol() {
    for (int i = 1; i <= n; ++i) a[i] = s[i] - '0';
    flag = 0;
    for (len = n; len <= 15 && !flag; ++len)
      for (int S = 0; S < (1 << len) && !flag; ++S) {
	for (int i = 1; i <= len; ++i) t[i] = ((S >> (i - 1)) & 1);
	chk();
      }
    if (!flag) puts("Impossible");
  }
}

namespace sub2 {
  bitset <K> f[2 * K][55];
  
  //  bool t[2 * K], a[N]; int tot;
  
  void print(int i, int j, int k) {
    if (i == 0) return;
    if (j == 1) {
      cout << 1;
      for (int J = 1; J <= n - 1; ++J)
	if (f[i - 1][J][k]) {
	  print(i - 1, J, k);
	  return;
	}
    }
    else {
      cout << 0;
      print(i - 1, j - 1, k - (j - 1));
    }
  }
  void sol() {
    int lim = 2 * k + 2; // mention limit ! ! !
    for (int i = 0; i <= lim; ++i)
      for (int j = 1; j <= n; ++j)
	f[i][j].reset();
    f[0][1][0] = 1;
    for (int i = 0; i < lim; ++i)
      for (int j = 1; j <= i + 1 && j <= n - 1; ++j) {
	f[i + 1][1] |= f[i][j];
	int d = j;
	if (j + 1 <= n - 1)
	  f[i + 1][j + 1] |= (f[i][j] << j);
      }
    int ans = inf;
    for (int i = 0; i <= lim; ++i) {
      for (int len = n - 1, val = n * (n - 1) / 2; ; ++len, val += n - 1) {
	if (val > k) break;
	if (f[i][1][k - val]) ans = min(ans, len + i);
      }
    }

    if (ans == inf) {
      puts("Impossible");
      return;
    }

    bool flag = 0;
    for (int i = 0; i <= lim && !flag; ++i) {
      for (int len = n, val = n * (n - 1) / 2 + n - 1; !flag; ++len, val += n - 1) {
	if (val > k) break;
	if (f[i][1][k - val]) {
	  for (int j = 1; j <= len; ++j) cout << 0;
	  print(i, 1, k - val);
	  flag = 1;
	}
      }
    }
    cout << endl;
  }
}

namespace sub3 {
  bitset <K> f[K][55][2];
  void print(int i, int j, int o, int k) {
    if (i == 0) return;
    if (j == 1) {
      cout << 0;
      for (int J = 1; J <= i && J <= n + 1; ++J)
	if (f[i - 1][J][o][k - i]) {
	  print(i - 1, J, o, k - i);
	  return;
	}
    }
    else {
      cout << 1;
      for (int J = 1; J <= i && J <= n + 1; ++J)
	for (int O = 0; O < 2; ++O) {
	  int nxt = min(J + 1, n + 1);
	  if (nxt <= n) {
	    if (nxt == j && o == O && f[i - 1][J][O][k - i]) {
	      print(i - 1, J, O, k - i);
	      return;
	    }
	  }
	  else {
	    if (nxt == j && o == 1 && f[i - 1][J][O][k - (n - 1)]) {
	      print(i - 1, J, O, k - (n - 1));
	      return;
	    }
	  }
	}
    }
  }
  void sol() {
    int lim = k + 2;
    for (int i = 0; i <= lim; ++i)
      for (int j = 1; j <= n + 1; ++j)
	for (int o = 0; o < 2; ++o)
	  f[i][j][o].reset();
    f[0][1][0][0] = 1;
    for (int i = 0; i < lim; ++i)
      for (int j = 1; j <= i + 1 && j <= n + 1; ++j)
	for (int o = 0; o < 2; ++o) {
	  f[i + 1][1][o] |= (f[i][j][o] << (i + 1));
	  int nxt = min(j + 1, n + 1);
	  if (nxt <= n)
	    f[i + 1][nxt][o] |= (f[i][j][o] << (i + 1));
	  else f[i + 1][nxt][1] |= (f[i][j][o] << (n - 1));
	}
    bool flag = 0;
    for (int i = n; i <= lim && !flag; ++i)
      for (int j = 1; j <= i + 1 && j <= n + 1 && !flag; ++j)
	if (f[i][j][1][k]) {
	  print(i, j, 1, k);
	  flag = 1;
	}
    if (!flag) puts("Impossible");
    else cout << endl;
  }
}

bool END;

signed main() {
  file_in(string), file_out(string);
  IN(cid), IN(t_c);
  while (t_c--) {
    IN(n), IN(k), scanf(" %s", s + 1);
    if (cid <= 3) sub1 :: sol();
    if (cid >= 4 && cid <= 6) sub2 :: sol();
    if (cid >= 7 && cid <= 9) sub3 :: sol();
  }
  return 0;
}
