#include <fstream>
#include <algorithm>
#include <numeric>
#include <vector>

using namespace std;
using LL = long long;

ifstream cin("industry.in");
ofstream cout("industry.out");

const LL kMaxN = 1e5 + 5, kMaxM = 2005;

LL d[kMaxN], dfn[kMaxN], tag[4 * kMaxN], tr[4 * kMaxN], top[kMaxN], fa[kMaxN], son[kMaxN], siz[kMaxN], dep[kMaxN], l[kMaxN], ans[kMaxM][kMaxM], sum[kMaxN], id[kMaxN], c, t, n, m, cnt;
vector<LL> e[kMaxN], v1, v2;

void taoyuanming() {
  LL zrr = find_if(d + 1, d + n + 1, [&](LL x) { return x == n - 1; }) - d;
  auto flower = [&](LL x, LL y) {
    if (x == zrr) {
      return y == x ? 1 : 2;
    }
    return y == x ? 1 : y == zrr ? 2 : 3;
  };
  cin >> m;
  for (LL s, t, ox, oy, r; m; m--) {
    cin >> s >> t >> ox >> oy >> r;
    v1.clear(), v2.clear();
    if (ox == 0) {
      v1.push_back(s);
    } else {
      v1.push_back(zrr);
      if (s != zrr) {
        v1.push_back(s);
      }
      if (t != zrr) {
        v1.push_back(t);
      }
    }
    if (oy == 0) {
      v2.push_back(t);
    } else {
      v2.push_back(zrr);
      if (s != zrr) {
        v2.push_back(s);
      }
      if (t != zrr) {
        v2.push_back(t);
      }
    }
    LL ans = 0;
    for (LL i : v1) {
      for (LL j : v2) {
        ans += flower(i, j) <= r;
      }
    }
    cout << ans << '\n';
  }
}

void dfs1(LL x, LL f) {
  fa[x] = f;
  siz[x] = 1;
  dep[x] = dep[f] + 1;
  for (LL i : e[x]) {
    if (i == f) {
      continue;
    }
    dfs1(i, x);
    siz[x] += siz[i];
    if (siz[i] > siz[son[x]]) {
      son[x] = i;
    }
  }
}

void dfs2(LL x, LL t) {
  top[x] = t;
  dfn[x] = ++cnt;
  if (!son[x]) {
    return;
  }
  dfs2(son[x], t);
  for (LL i : e[x]) {
    if (i == fa[x] || i == son[x]) {
      continue;
    }
    dfs2(i, i);
  }
}

void addTag(LL p, LL l, LL r, LL d) {
  tag[p] += d;
  tr[p] += (r - l + 1) * d;
}

void pushDown(LL p, LL l, LL r) {
  if (!tag[p]) {
    return;
  }
  LL m = (l + r) / 2;
  addTag(2 * p, l, m, tag[p]);
  addTag(2 * p + 1, m + 1, r, tag[p]);
  tag[p] = 0;
}

void modify(LL p, LL l, LL r, LL s, LL t, LL d) {
  if (s <= l && r <= t) {
    addTag(p, l, r, d);
    return;
  }
  pushDown(p, l, r);
  LL m = (l + r) / 2;
  if (s <= m) {
    modify(2 * p, l, m, s, t, d);
  }
  if (m < t) {
    modify(2 * p + 1, m + 1, r, s, t, d);
  }
  tr[p] = tr[2 * p] + tr[2 * p + 1];
}

LL query(LL p, LL l, LL r, LL s, LL t) {
  if (s <= l && r <= t) {
    return tr[p];
  }
  pushDown(p, l, r);
  LL m = (l + r) / 2, res = 0;
  if (s <= m) {
    res += query(2 * p, l, m, s, t);
  }
  if (m < t) {
    res += query(2 * p + 1, m + 1, r, s, t);
  }
  return res;
}

void modify(LL x, LL y, LL d) {
  for (; top[x] != top[y]; x = fa[top[x]]) {
    if (dep[top[x]] < dep[top[y]]) {
      swap(x, y);
    }
    modify(1, 1, n, dfn[top[x]], dfn[x], d);
  }
  if (dep[x] > dep[y]) {
    swap(x, y);
  }
  modify(1, 1, n, dfn[x], dfn[y], d);
}

LL query(LL x, LL y) {
  LL res = 0;
  for (; top[x] != top[y]; x = fa[top[x]]) {
    if (dep[top[x]] < dep[top[y]]) {
      swap(x, y);
    }
    res += query(1, 1, n, dfn[top[x]], dfn[x]);
  }
  if (dep[x] > dep[y]) {
    swap(x, y);
  }
  res += query(1, 1, n, dfn[x], dfn[y]);
  return res;
}

void zhuruirong() {
  dfs1(1, 0);
  dfs2(1, 1);
  cin >> m;
  for (LL s, t, ox, oy, r; m; m--) {
    cin >> s >> t >> ox >> oy >> r;
    if (ox == 0) {
      modify(s, s, 1);
    } else {
      modify(s, t, 1);
    }
    if (oy == 0) {
      cout << query(t, t) << '\n';
    } else {
      cout << query(s, t) << '\n';
    }
    if (ox == 0) {
      modify(s, s, -1);
    } else {
      modify(s, t, -1);
    }
  }
}

void deek(LL x, LL y) {
  for (; x <= n; x += x & -x) {
    tr[x] += y;
  }
}

LL peek(LL x) {
  LL res = 0;
  for (; x; x -= x & -x) {
    res += tr[x];
  }
  return res;
}

void vanyousee(LL x, LL f) {
  dfn[x] = ++cnt;
  siz[x] = 1;
  for (LL i : e[x]) {
    if (i == f) {
      continue;
    }
    vanyousee(i, x);
    l[x] = max(l[x], l[i] + 1);
    siz[x] += siz[i];
  }
}

void sexyfish(LL x, LL f) {
  LL cnt = 0;
  for (LL i : e[x]) {
    if (i == f) {
      continue;
    }
    sexyfish(i, x);
    cnt++;
  }
  if (!cnt) {
    sum[x] = 1;
    deek(dfn[x], sum[x]);
  } else {
    sum[x] = peek(dfn[x] + siz[x] - 1) - peek(dfn[x] - 1);
    deek(dfn[x], sum[x]);
  }
}

void single() {
  auto cmp = [&](LL i, LL j) {
    // return l[i] != l[j] ? l[i] > l[j] : sum[i] > sum[j];
    return l[i] > l[j];
  };
  auto notsame = [&](LL i, LL j) {
    // return l[i] != l[j] || sum[i] != sum[j];
    return l[i] != l[j];
  };
  for (LL i = 1; i <= n; i++) {
    fill(l + 1, l + n + 1, 1);
    vanyousee(i, 0);
    sexyfish(i, 0);
    iota(id + 1, id + n + 1, 1);
    sort(id + 1, id + n + 1, cmp);
    LL cnt = 0;
    for (LL j = 1; j <= n; j++) {
      if (notsame(id[j - 1], id[i])){
        cnt = j;
      }
      ans[i][id[j]] = cnt;
    }
  }
  cin >> m;
  for (LL s, t, ox, oy, r; m; m--) {
    cin >> s >> t >> ox >> oy >> r;
    cout << (ans[s][t] <= r) << '\n';
  }
}

int main() {
  cin.tie(0)->sync_with_stdio(0);
  cin >> c >> n;
  for (LL i = 1, u, v; i < n; i++) {
    cin >> u >> v;
    e[u].push_back(v);
    e[v].push_back(u);
    d[u]++, d[v]++;
  }
  if (c == 1) {
    taoyuanming();
  } else if (c == 2) {
    zhuruirong();
  } else if (5 <= c && c <= 8) {
    single();
  }
  return 0;
}