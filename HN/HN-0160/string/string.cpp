// recollector
// start coding at: 10:45

#include<bits/stdc++.h>
#define rep(i,l,r) for (int i = l; i <= r; i ++)
#define rrp(i,l,r) for (int i = l; i >= r; i --)
using namespace std;
const int N = 205, K = 3005, C = 80;

int n, m, k;
bool a[N];
struct node {
  int s, l, c, v;
  node() {}
  node(int x, int y, int z, int t) : s(x), l(y), c(z), v(t) {}
  bool operator==(const node &x) const {
    return x.s == s && x.l == l && x.c == c && x.v == v;
  }
} tr[N][2];
int pre[K][N][C][2];
int8_t Fk[K][N][C][2];
int bor[N], dis[N];

void work(int p) {
  rep (o, 0, 1) {
    tr[p][o].c = 0;
    for (int u = p; ; u = bor[u]) {
      tr[p][o].c += (o < a[u + 1]);
      if (!u) break;
    }
  }
}

node get(int s, int l, int c, int v, int o) {
  c += tr[l][o].c, v |= tr[l][o].v, l = tr[l][o].l, s += dis[l] + c;
  return {s, l, c, v};
}

void solve(node x) {
  auto [s, l, c, v] = x;
  if (s == 0 && l == 0 && c == 0 && v == 0) return ;
  // cerr << s << ' ' << l << ' ' << c << ' ' << v << '\n';
  int y = pre[s][l][c][v], o = Fk[s][l][c][v];
  s -= dis[l] + c, c -= tr[y][o & 1].c, v = (o >> 1 & 1);
  solve({s, y, c, v}), cout << (o & 1);
}

node Q[N * K * C * 2];
int hd, tl;

void fakemain() {
  cin >> n >> k;
  rep (i, 1, n) { char c; cin >> c, a[i] = (c & 1); }
  m = 0;
  while (m * (m + 1) / 2 <= k) ++ m;
  rep (i, 0, k) rep (j, 0, n) 
  rep (c, 0, m) rep (o, 0, 1) 
    pre[i][j][c][o] = Fk[i][j][c][o] = -1;
  rep (i, 0, n) dis[i] = bor[i] = 0, tr[i][0] = tr[i][1] = node();
  rep (i, 2, n) {
    int j = bor[i - 1];
    while (j && a[j + 1] != a[i]) j = bor[j];
    bor[i] = j + (a[j + 1] == a[i]);
  }
  rep (i, 1, n - 1) dis[i] = dis[bor[i]] + 1;
  rep (i, 0, n - 1) {
    if (i < n - 1) {
      tr[i][a[i + 1]].l = i + 1;
      tr[i][1 - a[i + 1]].l = tr[bor[i]][1 - a[i + 1]].l;
      work(i);
    } else {
      rep (o, 0, 1) tr[i][o] = tr[bor[i]][o];
      tr[i][a[n]].v = 1;
      if (a[n] == 1) ++ tr[i][0].c;
    }
    // cerr << ":::" << i << '\n';
    // rep (o, 0, 1) {
    //   cerr << "::::" << o << '\n';
    //   cerr << tr[i][o].l << ' ' << tr[i][o].v << ' ' << tr[i][o].c << '\n';
    // }
  }
  hd = 1, tl = 0;
  Q[++ tl] = {0, 0, 0, 0};
  auto print = [&](int a, int b, int c, int d) {
    cerr << '(' << a << ',' << b << ',' << c << ',' << d << ')';
  };
  auto debug = [&](int a, int b, int c, int d, int e) {
    auto [u, v, w, x] = get(a, b, c, d, e);
    print(a, b, c, d), cerr << "--" << e << "-->", print(u, v, w, x);
    cerr << '\n';
  };
  // debug(0, 0, 0, 0, 0);
  // debug(1, 0, 1, 0, 1);
  // debug(3, 1, 1, 0, 0);
  // debug(5, 2, 1, 0, 1);
  while (hd <= tl) {
    auto [s, l, c, v] = Q[hd]; ++ hd;
    // cerr << s << ' ' << l << ' ' << c << ' ' << v << '\n';
    if (s == k && v == 1) {
      solve({s, l, c, v}); cout << '\n'; 
      return ;
    }
    // cerr << "fuck u\n";
    rep (o, 0, 1) {
      node nxt = get(s, l, c, v, o);
      auto [a, b, t, p] = nxt;
      // cerr << "fuck" << o << '\n';
      // cerr << a << ' ' << b << ' ' << t << ' ' << p
      // << ' ' << pre[a][b][t][p].s << '\n';
      if (a <= k && pre[a][b][t][p] == -1) {
        Fk[a][b][t][p] = o + 2 * v;
        pre[a][b][t][p] = l, Q[++ tl] = nxt;
      }
    }
  }
  cout << "Impossible\n";
}
 
signed main() {
  ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  int c, T = 1;
  cin >> c >> T;
  while (T --) fakemain();
  return 0;
}
