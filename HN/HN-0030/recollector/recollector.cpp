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

const int N = 5005, mod = 998244353;

void add(int & x, int y) {x += y; if (x >= mod) x -= mod;}
int pls(int x, int y) {x += y; if (x >= mod) x -= mod; return x;}
void dec(int & x, int y) {x += mod - y; if (x >= mod) x -= mod;}
int sub(int x, int y) {x += mod - y; if (x >= mod) x -= mod; return x;}
int mul(int x, int y) {return 1ull * x * y % mod;}

int cid, t_c, n, dep[N], sn[N], sz[N];
int f[N][N], g[N], h[N], iv[N], inv[N], val[N];
int p[N], buf[N];
vi <int> G[N];

bool END;

int qpow(int a, int b) {
  int s = 1;
  while (b) {
    if (b & 1) s = mul(s, a);
    a = mul(a, a), b >>= 1;
  } return s;
}

void add_e(int x, int y) {G[x].pb(y);}

void ins(int x, int & lim) {
  for (int i = 0; i <= lim + dep[x]; ++i) h[i] = 0;
  for (int i = 0; i <= lim; ++i)
    for (int j = 1; j <= dep[x]; ++j)
      add(h[i + j], mul(g[i], f[x][j]));
  lim += dep[x];
  for (int i = 0; i <= lim; ++i) g[i] = h[i];
}

void del(int x, int lim) {
  for (int i = 1; i <= dep[x]; ++i) iv[i] = qpow(f[x][i], mod - 2);
  for (int i = lim; i; --i) {
    int up = min(i, dep[x]), s = 0;
    for (int j = up - 1; j >= 0 && i - j <= lim - dep[x]; --j)
      add(s, mul(f[x][j], val[i - j]));
    val[i - up] = mul(sub(g[i], s), iv[up]);
  }
  lim -= dep[x];
  for (int i = 0; i <= lim; ++i) g[i] = val[i];
}

void dfs(int x, int fa) {
  sn[x] = 0, sz[x] = 1;
  for (auto y : G[x])
    if (y ^ fa) {
      dfs(y, x);
      sz[x] += sz[y];
      if (dep[y] >= dep[sn[x]]) sn[x] = y;
    }
  dep[x] = dep[sn[x]] + 1;
}

void prt(int lim) {
  for (int i = 0; i <= lim; ++i) write_s(g[i]);
  cout << endl;
}

void dfs2(int x, int fa) {
  for (int i = 0; i <= dep[x]; ++i) f[x][i] = 0;
  if (!sn[x]) {
    f[x][1] = 1;
    return;
  }
  for (auto y : G[x])
    if (y ^ fa) dfs2(y, x);
  int lim = 0; g[0] = 1;
  for (auto y : G[x])
    if (y ^ fa) {
      ins(y, lim);
    }
  for (int i = 0; i <= lim; ++i) buf[i] = g[i];
  for (auto y : G[x])
    if (y != fa && y != sn[x]) {
      del(y, lim);
      for (int i = 0; i <= lim - dep[y]; ++i)
	for (int j = 1; j <= dep[y]; ++j) {
	  int tmp = mul(mul(g[i], f[y][j]), mul(j, inv[i + j]));
	  add(f[x][j + 1], tmp);
	  add(p[y], tmp);
	}
      for (int i = 0; i <= lim; ++i) g[i] = buf[i];
    }
  
  lim = 0; g[0] = 1;
  for (auto y : G[x]) if (y != fa && y != sn[x]) ins(y, lim);
  int y = sn[x];
  for (int i = 0; i <= lim; ++i)
    for (int j = 1; j <= dep[y]; ++j) {
      int tmp = mul(mul(g[i], f[y][j]), mul(j, inv[i + j]));
      add(f[x][j + 1], tmp);
      add(p[y], tmp);
    }
}

signed main() {
  file_in(recollector), file_out(recollector);
  inv[1] = 1; for (int i = 2; i < N; ++i) inv[i] = mul(mod - mod / i, inv[mod % i]);
  IN(cid), IN(t_c);
  while (t_c--) {
    IN(n);
    for (int i = 1; i <= n; ++i) G[i].clear(), p[i] = 0;
    for (int i = 1, x, y; i < n; ++i) IN(x), IN(y), add_e(x, y), add_e(y, x);
    dfs(1, 0), dfs2(1, 0);
    int ans = 0;
    for (int i = 2; i <= n; ++i) add(ans, mul(sz[i], sub(1, p[i])));
    write(ans);
  }
  return 0;
}
