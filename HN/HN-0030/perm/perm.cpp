#include "perm.h"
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

const int N = 3e4 + 5;

int cid, t_c, t[N], f[N];
int a[N], l[N], r[N];
bool use[N];

bool END;

void init(int c, int t) {
  cid = c, t_c = t;
}

int find(int x) {return x == f[x] ? x : f[x] = find(f[x]);}

vi <int> perm(int n) {
  t[n - 1] = n; int pos = 0;
  for (int i = 0; i <= n; ++i) f[i] = i;
  for (int i = 0; i < n; ++i) use[i] = 0;
  for (int i = 0; i < n; ++i) r[i] = n - 1, l[i] = 0;
  for (int i = n - 2; i >= 0; --i) {
    t[i] = query(0, i);
    if (t[i]) r[t[i] - 1] = min(r[t[i] - 1], i);
    if (t[i] < t[i + 1]) a[i + 1] = t[i], use[t[i]] = 1, f[i + 1] = i + 2;
    if (!t[i]) {pos = i + 1; break;}
  }
  t[0] = n;
  for (int i = 1; i <= pos; ++i) {
    t[i] = query(i, n - 1);
    if (t[i]) l[t[i] - 1] = max(l[t[i] - 1], i);
    if (t[i] < t[i - 1]) a[i - 1] = t[i], use[t[i]] = 1, f[i - 1] = i;
  }
  for (int i = n - 2; i >= 0; --i) l[i] = max(l[i], l[i + 1]), r[i] = min(r[i], r[i + 1]);
  for (int i = 0; i < n; ++i) {
    if (use[i]) continue;
    int x = find(l[i]); f[x] = x + 1;
    a[x] = i;
  }
  vi <int> vc;
  for (int i = 0; i < n; ++i) vc.pb(a[i]);
  return vc;
}
