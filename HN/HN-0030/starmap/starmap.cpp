#include "starmap.h"
#include <bits/stdc++.h>
#define file_in(x) (freopen(#x".in", "r", stdin))
#define file_out(x) (freopen(#x".out", "w", stdout))
#define ll long long
#define vi vector
#define fi fisrt
#define se second
#define mk make_pair
#define pb push_back

using namespace std;

char _c; bool _f; template <class T> void IN(T & x) {
  _f = x = 0; while (_c = getchar(), !isdigit(_c)) {if (_c == '-') _f = 1;}
  while (isdigit(_c)) {x = x * 10 + _c - '0', _c = getchar();} if (_f) x = -x;
}

template <class T> void _write(T x) {
  if (x < 0) return putchar('-'), _write(-x);
  if (x > 9) _write(x / 10);
  putchar('0' + (x % 10));
}
template <class T> void write(T x) {_write(x), putchar('\n');}
template <class T> void write_s(T x) {_write(x), putchar(' ');}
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

const int N = 505;

int cid, t_c;
int n, m, k, p;
bool a[N][N];

random_device seed;
mt19937 g_f(seed());

namespace sub1 {
  int w[N], tot, sum;
  int st[N], idx;
  int ans; vi <int> vc;
  int lim;
  bool b[N][N];

  void upd() {
    if (sum > ans) {
      ans = sum;
      vc.clear();
      for (int i = 1; i <= idx; ++i)
	vc.pb(st[i]);
    }
  }

  void work(int S) {
    for (int i = 1; i <= n; ++i)
      if ((S >> (i - 1)) & 1) {
	for (int j = i + 1; j <= n; ++j)
	  if ((S >> (j - 1)) & 1) {
	    if (a[i][j]) sum--;
	    else sum++;
	    a[i][j] ^= 1;
	  }
      }
  }

  void dfs(int x) {
    if (lim <= 0) return;
    upd();
    if (x > tot) return;
    st[++idx] = w[x], work(w[x]), dfs(x + 1);
    idx--, work(w[x]), dfs(x + 1);
  }
  
  void sol() {
    tot = 0;
    for (int s = 0; s < (1 << n); ++s)
      if (__builtin_popcount(s) == k)
	w[++tot] = s;
    ans = 0, vc.clear(), sum = m;
    for (int i = 1; i < n; ++i)
      for (int j = i + 1; j <= n; ++j)
	b[i][j] = a[i][j];
    lim = 1e4;
    while (lim--) {
      for (int i = 1; i < n; ++i)
	for (int j = i + 1; j <= n; ++j)
	  a[i][j] = b[i][j];
      sum = m;
      shuffle(w + 1, w + 1 + tot, g_f);
      idx = 0;
      for (int i = 1; i <= tot; ++i)
	st[++idx] = w[i], work(w[i]), upd();
    }
    report(ans);
    for (auto s : vc) {
      vi <int> v;
      for (int i = 1; i <= n; ++i) if ((s >> (i - 1)) & 1) v.pb(i);
      invert(v);
    }
  }
}

void init(int c, int t) {
  cid = c, t_c = t; 
}

void starmap(int _n, int _m, int _k, int _p, vi <int> u, vi <int> v) {
  n = _n, m = _m, k = _k, p = _p;
  for (int i = 1; i <= n; ++i)
    for (int j = i + 1; j <= n; ++j)
      a[i][j] = 0;
  for (int i = 0; i < m; ++i) a[u[i]][v[i]] = 1;
  sub1 :: sol();
}

bool END;
