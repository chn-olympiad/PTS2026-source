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

const int N = 4e5 + 5, M = 2005;

int cid, n, m;
vi <int> G[N];

namespace sub1 {
  int f[N], dep[N];
  void dfs(int x, int fa) {
    f[x] = fa, dep[x] = dep[fa] + 1;
    for (auto y : G[x]) if (y ^ fa) dfs(y, x);
  }
  vi <int> get(int s, int t, int tp) {
    if (tp == 0) return {s};
    vi <int> v;
    if (dep[s] < dep[t]) swap(s, t);
    while (dep[s] > dep[t]) v.pb(s), s = f[s];
    while (s ^ t) v.pb(s), v.pb(t), s = f[s], t = f[t];
    v.pb(s);
    return v;
  }
  int chk(int x, int y, int r) {
    if (x == y) return 1;
    if (G[x].size() == n - 1) return r >= 2;
    else {
      if (G[y].size() == n - 1) return r >= 2;
      else return r >= 3;
    }
    return 0;
  }
  void sol() {
    dfs(1, 0);
    IN(m);
    while (m--) {
      int s, t, ox, oy, r;
      IN(s), IN(t), IN(ox), IN(oy), IN(r);
      vi <int> vx = get(s, t, ox), vy = get(t, s, oy);
      int ans = 0;
      for (auto x : vx) for (auto y : vy) ans += chk(x, y, r);
      write(ans);
    }
  }
}

namespace sub2 {
  int sz[N], d[N], SZ[N], f[N], tot;
  int dfn[N], num;
  int id[N], cnt[N], dy[N], idx;
  
  void dfs(int x, int fa) {
    sz[x] = 1, f[x] = fa, dfn[x] = ++num;
    for (auto y : G[x]) if (y ^ fa) dfs(y, x), sz[x] += sz[y];
  }
  bool cmp(int x, int y) {return SZ[x] < SZ[y];}
  void dfs1(int x, int fa, int op) {
    cnt[id[x]] += op;
    for (auto y : G[x]) if (y ^ fa) dfs1(y, x, op);
  }
  void work(int x, vi <int> & v) {
    v.clear();
    if (x <= n) {
      dfs1(x, f[x], 1), cnt[id[x]]--;
    }
    else if (x <= 2 * n) {
      x -= n;
      dfs1(1, 0, 1), dfs1(x, f[x], -1);
      int y = f[x];
      while (y) {
	cnt[id[y]]--;
	if (y != 1) cnt[id[y + n]]++;
	y = f[y];
      }
    }
    else {
      x -= (2 * n);
      dfs1(1, 0, 1);
      int y = x;
      while (y) {
	cnt[id[y]]--;
	if (y != 1) cnt[id[y + n]]++;
	y = f[y];
      }
    }
    
    for (int i = idx; i; --i) {
      for (int j = 1; j <= cnt[i]; ++j) v.pb(i);
    }
    for (int i = 1; i <= idx; ++i) cnt[i] = 0;
  }

  int comp(vi <int> & a, vi <int> & b) {
    int sa = a.size(), sb = b.size();
    for (int i = 0; i < min(sa, sb); ++i) {
      if (a[i] > b[i]) return 2;
      if (a[i] < b[i]) return 0;
    }
    if (sa < sb) return 0;
    if (sa > sb) return 2;
    return 1;
  }

  void prt(vi <int> v) {
    for (auto t : v) write_s(t);
    cout << endl;
  }
  
  void sol() {
    dfs(1, 0);
    for (int i = 2; i <= n; ++i) d[++tot] = i, SZ[i] = sz[i];
    for (int i = 2; i <= n; ++i) d[++tot] = n + i, SZ[n + i] = n - sz[i];
    for (int i = 1; i <= n; ++i) d[++tot] = n + n + i, SZ[n + n + i] = n;
    sort(d + 1, d + 1 + tot, cmp);
    for (int i = 1; i <= tot; ++i) {
      int x = d[i]; vi <int> v;
      work(x, v);
      int l = 1, r = idx, p = 0;
      bool flag = 0;
      while (l <= r) {
	int mid = (l + r) >> 1;
	vi <int> t; work(dy[mid], t);
	int res = comp(t, v);
	if (res == 1) {
	  id[x] = mid, flag = 1;
	  break;
	}
	if (res == 0) p = mid, l = mid + 1;
	else r = mid - 1;
      }
      if (flag) continue;
      for (int j = 1; j < i; ++j) if (id[d[j]] > p) id[d[j]]++;
      for (int j = idx + 1; j > p + 1; --j) dy[j] = dy[j - 1];
      dy[p + 1] = x, id[x] = p + 1;
      idx++;
    }
    IN(m);
    while (m--) {
      int s, t, ox, oy, r;
      IN(s), IN(t), IN(ox), IN(oy), IN(r);
      for (int i = 1; i <= n; ++i) { // mention limit
	if (i == s) cnt[id[i + n + n]]++;
	if (dfn[s] >= dfn[i] && dfn[s] < dfn[i] + sz[i]) {
	  if (i != 1)
	    cnt[id[i + n]]++;
	}
	else cnt[id[i]]++;
      }
      for (int i = idx - 1; i; --i) cnt[i] += cnt[i + 1];
      int ans = 0;
      if (t == s) ans = 1;
      else if (dfn[s] >= dfn[t] && dfn[s] < dfn[t] + sz[t]) {
	while (f[s] != t) s = f[s];
	ans = (cnt[id[n + s] + 1] + 1 <= r);
      }
      else ans = (cnt[id[t] + 1] + 1 <= r);
      write(ans);
      for (int i = 0; i <= idx; ++i) cnt[i] = 0;
    }
  }
}

namespace sub3 {
  int f[20][N], dep[N];
  void dfs(int x, int fa) {
    f[0][x] = fa, dep[x] = dep[fa] + 1;
    for (int i = 1; i < 20; ++i) f[i][x] = f[i - 1][f[i - 1][x]];
    for (auto y : G[x]) if (y ^ fa) dfs(y, x);
  }
  int lca(int x, int y) {
    if (dep[x] < dep[y]) swap(x, y);
    for (int i = 19; i >= 0; --i) if (dep[x] - (1 << i) >= dep[y]) x = f[i][x];
    if (x == y) return x;
    for (int i = 19; i >= 0; --i) if (f[i][x] ^ f[i][y]) x = f[i][x], y = f[i][y];
    return f[0][x];
  }
  int dis(int x, int y) {return dep[x] + dep[y] - 2 * dep[lca(x, y)];}
  void sol() {
    dfs(1, 0);
    IN(m);
    while (m--) {
      int s, t, ox, oy, r;
      IN(s), IN(t), IN(ox), IN(oy), IN(r);
      if (ox && oy) {
	write(dis(s, t) + 1);
      }
      else if (ox || oy) {
	write(1);
      }
      else {
	if (s == t) write(1);
	else write(0);
      }
    }
  }
}

bool END;

void add_e(int x, int y) {G[x].pb(y);}

signed main() {
  file_in(industry), file_out(industry);
  IN(cid), IN(n);
  for (int i = 1, x, y; i < n; ++i) IN(x), IN(y), add_e(x, y), add_e(y, x);
  if (cid == 1) sub1 :: sol();
  if (cid == 2) sub3 :: sol();
  if (cid >= 5 && cid <= 8) sub2 :: sol();
  return 0;
}
