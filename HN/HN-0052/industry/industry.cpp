// g++ -std=c++14 -Wall -O2 -fsanitize=address,undefined -o industry industry.cpp && ./industry
#include <bits/stdc++.h>

// #define int int64_t

using u64 = uint64_t;
using pii = std::pair<int, int>;

const int kMaxN = 2e5 + 5;

struct Query {
  int s1, t1, s2, t2, r;
} qq[kMaxN];

int cid, n, q, cnt;
int dfn_cnt, dfn[kMaxN], idx[kMaxN], sz[kMaxN], st[kMaxN][20], p[kMaxN];
int posg[kMaxN];
int initcnt[kMaxN];
int64_t res[kMaxN];
u64 pw[kMaxN];
std::vector<int> G[kMaxN], len[kMaxN], f[kMaxN], posnow[kMaxN];
std::vector<int> now[kMaxN];
std::vector<u64> hs[kMaxN];
std::vector<pii> vec[kMaxN];

int get(int x, int y) { return dfn[x] < dfn[y] ? x : y; }

int LCA(int x, int y) {
  if (x == y) return x;
  if (dfn[x] > dfn[y]) std::swap(x, y);
  int k = std::__lg(dfn[y] - dfn[x]);
  return get(st[dfn[x] + 1][k], st[dfn[y] - (1 << k) + 1][k]);
}

void dfs1(int u, int fa) {
  std::sort(G[u].begin(), G[u].end());
  st[dfn[u] = ++dfn_cnt][0] = p[u] = fa, idx[dfn[u]] = u;
  sz[u] = 1;
  for (int i = 0; i < G[u].size(); ++i) {
    if (G[u][i] == fa) {
      std::swap(G[u][i], G[u][0]);
      break;
    }
  }
  for (int i = 0; i < G[u].size(); ++i) {
    int v = G[u][i];
    if (v != fa) posg[v] = i;
  }
  len[u][0] = 1;
  for (auto v : G[u]) {
    if (v == fa) continue;
    dfs1(v, u);
    len[u][0] = std::max(len[u][0], len[v][0] + 1);
    sz[u] += sz[v];
  }
}

void dfs2(int u, int fa) {
  std::multiset<int> st;
  st.emplace(0);
  if (fa) st.emplace(len[fa][posg[u]]);
  for (auto v : G[u]) {
    if (v == fa) continue;
    st.emplace(len[v][0]);
  }
  for (auto v : G[u]) {
    if (v == fa) continue;
    st.erase(st.lower_bound(len[v][0]));
    len[u][posg[v]] = *st.rbegin() + 1;
    st.emplace(len[v][0]);
  }
  for (int i = 0; i < G[u].size(); ++i) vec[len[u][i]].emplace_back(u, i);
  // std::cerr << u << " : ";
  // for (int i = 0; i < G[u].size(); ++i) std::cerr << len[u][i] << ' ';
  // std::cerr << '\n';
  for (auto v : G[u]) {
    if (v == fa) continue;
    dfs2(v, u);
  }
}

int getposg(int u, int v) {
  if (p[u] == v) return 0;
  else return posg[v];
}

int getval(int u, int v) {
  // if (p[u] == v) return f[u][0];
  // else f[u][posg[v]];
  return f[u][getposg(u, v)];
}

void init(int u, int d) {
  if (initcnt[u] >= 2) return;
  now[u].clear();
  for (auto v : G[u]) {
    if (len[v][getposg(v, u)] < d)
      now[u].emplace_back(v);
  }
  assert(now[u].size() >= G[u].size() - 1);
  ++initcnt[u];
  std::sort(now[u].begin(), now[u].end(), [&] (int x, int y) {
    assert(getval(x, u) && getval(y, u));
    return getval(x, u) > getval(y, u);
  });
  for (int i = 0; i < G[u].size(); ++i) posnow[u][i] = -1;
  for (int i = 0; i < now[u].size(); ++i) posnow[u][getposg(u, now[u][i])] = i;
  hs[u].resize(now[u].size());
  for (int i = 0; i < now[u].size(); ++i) {
    hs[u][i] = (i == 0 ? 0 : hs[u][i - 1]) * 13331ull + getval(now[u][i], u);
  }
}

u64 gethash1(int u, int l, int r) {
  if (l > r) return 0;
  else return assert(r < hs[u].size()), hs[u][r] - (!l ? 0 : hs[u][l - 1]) * pw[r - l + 1];
}

int getposn(int u, int p, int i) {
  if (i == -1) i = n;
  if (i < p) return p;
  else return p - 1;
}

u64 gethash(int u, int p, int i) {
  // now[u] 前 p 个个数去掉 i 的hash
  if (i == -1) i = n;
  if (i < p) return gethash1(u, 0, i - 1) * pw[p - i] + gethash1(u, i + 1, p);
  else return gethash1(u, 0, p - 1);
}

int check(pii a, pii b) { // 0 : <, 1 : >, 2 : =
  int u1, i1, u2, i2;
  std::tie(u1, i1) = a;
  std::tie(u2, i2) = b;
  i1 = posnow[u1][i1], i2 = posnow[u2][i2];
  int sz1 = now[u1].size() - (i1 != -1), sz2 = now[u2].size() - (i2 != -1);
  int L = 0, R = std::min(sz1, sz2) + 1, res = 0;
  while (L + 1 < R) {
    int mid = (L + R) >> 1;
    if (gethash(u1, mid, i1) == gethash(u2, mid, i2)) L = res = mid;
    else R = mid;
  }
  if (res < std::min(sz1, sz2)) {
    // std::cerr << "fuck " << u1 << ' ' << i1 << ' ' << u2 << ' ' << i2 << '\n';
    // std::cerr << "heigeee " << sz1 << ' ' << sz2 << ' ' << res << '\n';
    // if (u1 == 3) std::cerr << gethash(3, res + 1, i1) << ' ' << gethash(3, res + 1, i2) << '\n';
    // std::cerr << "dickkk " << gethash(2, 1, i1) << ' ' << gethash(2, 1, i2) << '\n';
    // for (auto v : now[u1]) std::cerr << getval(v, u1) << ' ';
    // std::cerr << '\n';
    assert(getval(now[u1][getposn(u1, res + 1, i1)], u1) != getval(now[u2][getposn(u2, res + 1, i2)], u2));
    return getval(now[u1][getposn(u1, res + 1, i1)], u1) > getval(now[u2][getposn(u2, res + 1, i2)], u2);
  } else {
    if (sz1 == sz2) return 2;
    else return sz1 > sz2;
  }
}

void getrk(int d) {
  static bool vis[kMaxN] = {0};
  for (auto pr : vec[d]) {
    int u, i;
    std::tie(u, i) = pr;
    init(u, d);
    // std::cerr << "heige " << u << ' ' << G[u][i] << '\n';
  }
  // if (d == 3) {
  //   for (auto v : now[3]) std::cerr << v << ' ';
  //   std::cerr << '\n';
  //   for (auto v : now[3]) std::cerr << getval(v, 3) << ' ';
  //   std::cerr << '\n';
  //   for (auto v : hs[3]) std::cerr << v << ' ';
  //   std::cerr << '\n';
  //   std::cerr << "dickkkk " << gethash(3, 2, 0) << ' ' << gethash(3, 2, 1) << '\n';
  //   // exit(0);
  //   // check({3, 1}, {3, 0});
  // }
  std::sort(vec[d].begin(), vec[d].end(), [&] (pii a, pii b) {
    return check(a, b) == 0;
  });
  pii lst = {0, 0};
  for (auto pr : vec[d]) {
    int u, i;
    std::tie(u, i) = pr;
    if (lst.first != 0 && check(lst, pr) == 2) f[u][i] = cnt;
    else f[u][i] = ++cnt;
    lst = pr;
    // std::cerr << "??? " << u << ' ' << G[u][i] << ' ' << f[u][i] << '\n';
  }
  // std::cerr << "--------------\n";
}

void prework() {
  for (int i = 1; i <= n; ++i) {
    len[i].resize(G[i].size()), f[i].resize(G[i].size());
    posnow[i].resize(G[i].size(), -1);
  }
  pw[0] = 1;
  for (int i = 1; i <= n; ++i) pw[i] = 13331ull * pw[i - 1];
  dfs1(1, 0), dfs2(1, 0);
  for (int i = 1; i <= std::__lg(n); ++i)
    for (int j = 1; j <= n - (1 << i) + 1; ++j)
      st[j][i] = get(st[j][i - 1], st[j + (1 << (i - 1))][i - 1]);
  for (int i = 1; i <= n; ++i) {
    getrk(i);
  }
}

namespace Sub1 {
int res[2005][2005], len[kMaxN], p[2005][2005];
std::vector<int> vec[kMaxN];

bool equal(std::vector<int> a, std::vector<int> b) {
  if (a.size() != b.size()) return 0;
  for (int i = 0; i < a.size(); ++i)
    if (a[i] != b[i])
      return 0;
  return 1;
}

void dfs1(int u, int fa, int rt) {
  p[rt][u] = fa, len[u] = 1;
  for (auto v : G[u]) {
    if (v == fa) continue;
    dfs1(v, u, rt);
    len[u] = std::max(len[u], len[v] + 1);
  }
}

int query(int s, int t, int ox, int oy, int r) {
  std::vector<int> vx, vy;
  for (int i = (!ox ? s : t); i; i = p[s][i]) vx.emplace_back(i);
  for (int i = (!oy ? t : s); i; i = p[t][i]) vy.emplace_back(i);
  int ret = 0;
  for (auto x : vx)
    for (auto y : vy)
      ret += (res[x][y] <= r);
  return ret;
}

void dfs2(int u, int fa) {
  std::cerr << u << ' ';
  for (auto v : G[u]) {
    if (v == fa) continue;
    dfs2(v, u);
  }
}

void solve() {
  for (int i = 1; i <= n; ++i) {
    for (int j = 1; j <= n; ++j) vec[j].clear();
    dfs1(i, 0, i);
    static int f[kMaxN] = {0};
    static std::vector<int> vv[kMaxN];
    for (int j = 1; j <= n; ++j) vec[len[j]].emplace_back(j), f[j] = 0;
    int cnt = 0;
    for (int j = 1; j <= n; ++j) {
      for (auto u : vec[j]) {
        vv[u].clear();
        for (auto v : G[u]) {
          if (v == p[i][u]) continue;
          assert(f[v]);
          vv[u].emplace_back(f[v]);
        }
        std::sort(vv[u].begin(), vv[u].end(), std::greater<>());
      }
      std::sort(vec[j].begin(), vec[j].end(), [&] (int x, int y) {
        for (int k = 0; k < std::min(vv[x].size(), vv[y].size()); ++k) {
          if (vv[x][k] != vv[y][k]) return vv[x][k] < vv[y][k];
        }
        return vv[x].size() < vv[y].size();
      });
      // std::cerr << "fuck " << vec[j].size() << '\n';
      // if (j == 6) {
      //   for (auto x : vec[j]) std::cerr << x << ' ';
      //   std::cerr << '\n';
      // }
      for (int k = 0; k < vec[j].size(); ++k) {
        // std::cerr << "fuck " << vec[j][k] << '\n';
        if (k == 0 || !equal(vv[vec[j][k]], vv[vec[j][k - 1]])) f[vec[j][k]] = ++cnt;
        else f[vec[j][k]] = cnt;
      }
    }
    static int sum[kMaxN] = {0};
    std::fill_n(sum + 1, n, 0);
    for (int j = 1; j <= n; ++j) ++sum[f[j]];
    for (int j = n - 1; j; --j) sum[j] += sum[j + 1];
    for (int j = 1; j <= n; ++j) res[i][j] = sum[f[j] + 1] + 1;
    // std::cerr << "??? " << res[i][20] << '\n';
    // for (int j = 1; j <= n; ++j) std::cerr << res[i][j] << " \n"[j == n];
    // for (int j = 1; j <= n; ++j) std::cerr << f[j] << " \n"[j == n];
    // for (int j = 1; j <= n; ++j) std::cerr << len[j] << " \n"[j == n];
  }
  for (int cs = 1; cs <= q; ++cs) {
    int s, t, ox, oy, r;
    std::cin >> s >> t >> ox >> oy >> r;
    // if (cs == 284) std::cerr << s << ' ' << t << ' ' << ox << ' ' << oy << ' ' << r << '\n';
    std::cout << query(s, t, ox, oy, r) << '\n';
  }
}
} // namespace Sub1

namespace Sub2 {
int rt = 0;
int rk[2][3] = {0};

int query(int s, int t, int ox, int oy, int r) {
  if (s == t) return 1 <= r;
  std::vector<int> vx, vy;
  if (!ox) vx = {s};
  else if (s != rt && t != rt) vx = {s, t, rt};
  else vx = {s ^ t ^ rt, rt};
  if (!oy) vy = {t};
  else if (s != rt && t != rt) vy = {s, t, rt};
  else vy = {s ^ t ^ rt, rt};
  int ret = 0;
  for (auto x : vx) {
    for (auto y : vy) {
      if (x == rt) {
        if (y == x) ret += (1 <= r);
        else ret += (2 <= r);
      } else {
        if (y == x) ret += (1 <= r);
        else if (y == rt) ret += (2 <= r);
        else ret += (3 <= r);
      }
    }
  }
  return ret;
}

void solve() {
  for (int i = 1; i <= n; ++i)
    if (G[i].size() == n - 1)
      rt = i;
  for (int cs = 1; cs <= q; ++cs) {
    int s, t, ox, oy, r;
    std::cin >> s >> t >> ox >> oy >> r;
    std::cout << query(s, t, ox, oy, r) << '\n';
  }
}
} // namespace Sub2

namespace Sub3 {
int p[kMaxN], cnt[kMaxN][2];

void dfs(int u, int fa) {
  p[u] = fa;
  for (int o = 0; o < 2; ++o) cnt[u][o] = cnt[fa][o];
  cnt[u][1] += (G[u].size() == 1);
  for (auto v : G[u]) {
    if (v == fa) continue;
    dfs(v, u);
  }
}
std::vector<int> getpath(int x, int y) {
  int lca = LCA(x, y);
  std::vector<int> vec = {lca};
  for (; x != lca; x = p[x]) vec.emplace_back(x);
  for (; y != lca; y = p[y]) vec.emplace_back(y);
  return vec;
}

// std::pair<int, int> getcnt(int x, int y) {
//   int lca = LCA(x, y);
// }

int query(int s, int t, int ox, int oy, int r) {
  if (s == t) return 1 <= r;
  std::vector<int> vx, vy;
  if (!ox) vx = {s};
  else vx = getpath(s, t);
  if (!oy) vy = {t};
  else vy = getpath(s, t);
  static bool vis[kMaxN] = {0};
  for (auto i : vy) vis[i] = 1;
  int ret = 0;
  for (auto x : vx) ret += vis[x];
  for (auto i : vy) vis[i] = 0;
  return ret;
}

void solve() {
  dfs(1, 0);
  for (int cs = 1; cs <= q; ++cs) {
    int s, t, ox, oy, r;
    std::cin >> s >> t >> ox >> oy >> r;
    std::cout << query(s, t, ox, oy, r) << '\n';
  }
}
} // namespace Sub3

struct BIT {
  int c[kMaxN * 2];
  void upd(int x, int v) {
    for (; x <= cnt; x += x & -x) c[x] += v;
  }
  int qry(int x) {
    int ret = 0;
    for (; x; x -= x & -x) ret += c[x];
    return ret;
  }
  int qry(int l, int r) { return l <= r ? qry(r) - qry(l - 1) : 0; }
} bit;

int getval1(int u, int v) {
  if (dfn[v] < dfn[u] || dfn[v] > dfn[u] + sz[u] - 1) return f[u][0];
  int L = 0, R = G[u].size(), res = 0;
  while (L + 1 < R) {
    int mid = (L + R) >> 1, w = G[u][mid];
    if (dfn[w] <= dfn[v]) L = res = mid;
    else R = mid;
  }
  // std::cerr << u << ' ' << v << '\n';
  // for (int i = 0; i < G[u].size(); ++i) std::cerr << dfn[G[u][i]] << " ";
  // std::cerr << '\n';
  int w = G[u][res];
  assert(dfn[w] <= dfn[v] && dfn[v] <= dfn[w] + sz[w] - 1);
  return f[u][res];
}

namespace Sub4 {
std::vector<int> qv[kMaxN];

void dfs(int u, int fa) {
  bit.upd(f[u][0], -1), bit.upd(cnt, 1);
  for (auto id : qv[u]) {
    int v = qq[id].s2, r = qq[id].r;
    if (v == u) res[id] = (1 <= r);
    else res[id] = (bit.qry(getval1(v, u) + 1, cnt) + 1 <= r);
  }
  for (auto v : G[u]) {
    if (v == fa) continue;
    bit.upd(cnt, -1), bit.upd(getval(u, v), 1);
    dfs(v, u);
    bit.upd(cnt, 1), bit.upd(getval(u, v), -1);
  }
  bit.upd(f[u][0], 1), bit.upd(cnt, -1);
}

void solve() {
  for (int i = 1; i <= q; ++i) qv[qq[i].s1].emplace_back(i);
  for (int i = 1; i <= n; ++i) bit.upd(f[i][0], 1);
  dfs(1, 0);
  for (int i = 1; i <= q; ++i) std::cout << res[i] << '\n';
}
} // namespace Sub4

std::vector<int> getpath(int x, int y) {
  int lca = LCA(x, y);
  std::vector<int> vec = {lca};
  for (int i = x; i != lca; i = p[i]) vec.emplace_back(i);
  for (int i = y; i != lca; i = p[i]) vec.emplace_back(i);
  return vec;
}

const int kMaxT = kMaxN * 60;

struct Node {
  int ls, rs, cnt;
} tr[kMaxT];

int sgt_cnt;

int update(int x, int l, int r, int ql, int v) {
  int nz = ++sgt_cnt;
  tr[nz] = tr[x], tr[nz].cnt += v;
  if (l == r) return nz;
  int mid = (l + r) >> 1;
  if (ql <= mid) tr[nz].ls = update(tr[x].ls, l, mid, ql, v);
  else tr[nz].rs = update(tr[x].rs, mid + 1, r, ql, v);
  return nz;
}

int query(int x, int l, int r, int ql, int qr) {
  if (!x || l > qr || r < ql) return 0;
  else if (l >= ql && r <= qr) return tr[x].cnt;
  int mid = (l + r) >> 1;
  return query(tr[x].ls, l, mid, ql, qr) + query(tr[x].rs, mid + 1, r, ql, qr);
}

namespace Sub5 {
int rt[kMaxN], rt1[kMaxN];
std::vector<int> qv[kMaxN];

void dfs0(int u, int fa) {
  rt1[u] = update(rt1[fa], 1, cnt, f[u][0], 1);
  for (auto v : G[u]) {
    if (v == fa) continue;
    dfs0(v, u);
  }
}

void dfs(int u, int fa) {
  bit.upd(f[u][0], -1), bit.upd(cnt, 1);
  if (fa) rt[u] = update(rt[fa], 1, cnt, getval(fa, u), 1);
  for (auto id : qv[u]) {
    int s = qq[id].s2, t = qq[id].t2, r = qq[id].r;
    int lca = LCA(s, t);
    if (s != u) std::swap(s, t);
    // std::cerr << qq[id].s1 << ' ' << qq[id].t1 << ' ' << qq[id].s2 << ' ' << qq[id].t2 << '\n';
    assert(s == u);
    int L = 0, R = cnt + 1, lim = cnt + 1;
    while (L + 1 < R) {
      int mid = (L + R) >> 1;
      if (bit.qry(mid + 1, cnt) + 1 <= r) R = lim = mid;
      else L = mid;
    }
    res[id] = 1 + query(rt[s], 1, cnt, lim, cnt) - query(rt[lca], 1, cnt, lim, cnt);
    res[id] += query(rt1[t], 1, cnt, lim, cnt) - query(rt1[lca], 1, cnt, lim, cnt);
  }
  for (auto v : G[u]) {
    if (v == fa) continue;
    bit.upd(cnt, -1), bit.upd(getval(u, v), 1);
    dfs(v, u);
    bit.upd(cnt, 1), bit.upd(getval(u, v), -1);
  }
  bit.upd(f[u][0], 1), bit.upd(cnt, -1);
}

void solve() {
  for (int i = 1; i <= q; ++i) qv[qq[i].s1].emplace_back(i);
  for (int i = 1; i <= n; ++i) bit.upd(f[i][0], 1);
  dfs0(1, 0);
  dfs(1, 0);
  for (int i = 1; i <= q; ++i) std::cout << res[i] << '\n';
}
} // namespace Sub5

namespace Sub6 {
int rt[kMaxN], rt1[kMaxN];
std::vector<int> qv[kMaxN];

void dfs0(int u, int fa) {
  rt1[u] = update(rt1[fa], 1, cnt, f[u][0], 1);
  for (auto v : G[u]) {
    if (v == fa) continue;
    dfs0(v, u);
  }
}

void dfs(int u, int fa) {
  bit.upd(f[u][0], -1), bit.upd(cnt, 1);
  if (fa) rt[u] = update(rt[fa], 1, cnt, getval(fa, u), 1);
  for (auto id : qv[u]) {
    int L = 0, R = cnt + 1, lim = cnt + 1;
    while (L + 1 < R) {
      int mid = (L + R) >> 1;
      if (bit.qry(mid + 1, cnt) + 1 <= qq[id].r) R = lim = mid;
      else L = mid;
    }
    {
      int s = qq[id].s2, t = u, r = qq[id].r;
      int lca = LCA(s, t);
      if (s != u) std::swap(s, t);
      // std::cerr << qq[id].s1 << ' ' << qq[id].t1 << ' ' << qq[id].s2 << ' ' << qq[id].t2 << '\n';
      assert(s == u);
      res[id] += 1 + query(rt[s], 1, cnt, lim, cnt) - query(rt[lca], 1, cnt, lim, cnt);
      res[id] += query(rt1[t], 1, cnt, lim, cnt) - query(rt1[lca], 1, cnt, lim, cnt);
    }
    {
      int s = qq[id].t2, t = u, r = qq[id].r;
      int lca = LCA(s, t);
      if (s != u) std::swap(s, t);
      // std::cerr << qq[id].s1 << ' ' << qq[id].t1 << ' ' << qq[id].s2 << ' ' << qq[id].t2 << '\n';
      assert(s == u);
      res[id] += 1 + query(rt[s], 1, cnt, lim, cnt) - query(rt[lca], 1, cnt, lim, cnt);
      res[id] += query(rt1[t], 1, cnt, lim, cnt) - query(rt1[lca], 1, cnt, lim, cnt);
    }
    --res[id];
  }
  for (auto v : G[u]) {
    if (v == fa) continue;
    bit.upd(cnt, -1), bit.upd(getval(u, v), 1);
    dfs(v, u);
    bit.upd(cnt, 1), bit.upd(getval(u, v), -1);
  }
  bit.upd(f[u][0], 1), bit.upd(cnt, -1);
}

void solve() {
  int sum = 0;
  for (int i = 1; i <= q; ++i) {
    auto vec = getpath(qq[i].s1, qq[i].t1);
    for (auto x : vec) qv[x].emplace_back(i);
    sum += vec.size();
  }
  for (int i = 1; i <= n; ++i) bit.upd(f[i][0], 1);
  dfs0(1, 0);
  dfs(1, 0);
  for (int i = 1; i <= q; ++i) std::cout << res[i] << '\n';
}
} // namespace Sub6

void dickdreamer() {
  std::cin >> cid >> n;
  for (int i = 1; i < n; ++i) {
    int u, v;
    std::cin >> u >> v;
    G[u].emplace_back(v), G[v].emplace_back(u);
  }
  prework();
  std::cin >> q;
  if (cid == 1) return Sub2::solve();
  else if (cid == 2) return Sub3::solve();
  ++cnt;
  for (int i = 1; i <= q; ++i) {
    int s, t, ox, oy, r;
    std::cin >> s >> t >> ox >> oy >> r;
    // if (cs == 284) std::cerr << s << ' ' << t << ' ' << ox << ' ' << oy << ' ' << r << '\n';
    int s1, t1, s2, t2;
    if (ox == 0) s1 = t1 = s;
    else s1 = s, t1 = t;
    if (oy == 0) s2 = t2 = t;
    else s2 = s, t2 = t;
    qq[i] = {s1, t1, s2, t2, r};
  }
  if (cid >= 3 && cid <= 11) return Sub4::solve();
  else if (cid >= 12 && cid <= 14) return Sub5::solve();
  else if (cid >= 18 && cid <= 19) return Sub6::solve();
}

int32_t main() {
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
  std::ios::sync_with_stdio(0), std::cin.tie(0), std::cout.tie(0);
  int T = 1;
  // std::cin >> T;
  while (T--) dickdreamer();
  // std::cerr << 1.0 * clock() / CLOCKS_PER_SEC << "s\n";
  return 0;
}