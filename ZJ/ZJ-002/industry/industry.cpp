#include <bits/stdc++.h>
using namespace std;
#define LJY main
#define within :
#define For(i, j, k) for(int i = (j); i <= (k); i++)
#define ForDown(i, j, k) for(int i = (j); i >= (k); i--)
typedef long long ll;
typedef unsigned long long ull;
const int N = 1e5 + 5;
mt19937 rnd(chrono::system_clock::now().time_since_epoch().count());
int read() {
  char ch = getchar(); int x = 0, f = 1;
  while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
  while(ch >= '0' && ch <= '9') x = x * 10 + ch - '0', ch = getchar();
  return x * f;
}
int TestCase, n, m;
vector<int> G[N];
void solve1() {
  n = read(); vector<int> deg(n + 1);
  For(i, 1, n - 1) { int u = read(), v = read(); deg[u]++, deg[v]++;}
  int rt = 0; For(i, 1, n) if(deg[i] == n - 1) rt = i;
  int q = read(); while(q--) {
    int s = read(), t = read(), ox = read(), oy = read(), r = read();
    vector<int> X, Y;
    if(!ox) X = {s};
    else if(s == t) X = {s};
    else if(s == rt || t == rt) X = {s, t};
    else X = {s, t, rt};
    if(!oy) Y = {t};
    else if(s == t) Y = {s};
    else if(s == rt || t == rt) Y = {s, t};
    else Y = {s, t, rt};
    int ans = 0;
    for(int x within X) for(int y within Y) {
      if(x == y) ans += 1 <= r;
      else if(x == rt || y == rt) ans += 2 <= r;
      else ans += 3 <= r; 
    } printf("%d\n", ans);
  }
}
namespace Solver2 {
  int dep[N], dfn[N], idfn[N], cdfn, st[19][N];
  void dfs(int u, int fa) {
    dep[u] = dep[fa] + 1; idfn[dfn[u] = ++cdfn] = u; st[0][cdfn] = fa;
    for(int v within G[u]) if(v != fa) dfs(v, u);
  }
  int gmin(int x, int y) {return dfn[x] < dfn[y] ? x : y;}
  int LCA(int x, int y) {
    if(x == y) return x; if((x = dfn[x]) > (y = dfn[y])) swap(x, y);
    int len = __lg(y - (x++)); return gmin(st[len][x], st[len][y - (1 << len) + 1]);
  }
  int dist(int x, int y) {return dep[x] + dep[y] - 2 * dep[LCA(x, y)];}
  void solve2() {
    n = read(); For(i, 1, n - 1) {
      int u = read(), v = read();
      G[u].emplace_back(v), G[v].emplace_back(u);
    } dfs(1, 0);
    For(i, 1, __lg(n)) For(j, 1, n - (1 << i) + 1)
      st[i][j] = gmin(st[i - 1][j], st[i - 1][j + (1 << i - 1)]);
    int q = read(); while(q--) {
      int s = read(), t = read(), ox = read(), oy = read(), r = read();
      if(!ox && !oy) printf("%d\n", s == t);
      else if(!ox && oy) puts("1");
      else if(ox && !oy) puts("1");
      else printf("%lld\n", dist(s, t) + 1);
    }
  }
}
using Solver2::solve2;
ull hsh[N << 1]; int fa[N];
const ull C = 27426169;
ull shift(ull x) {x ^= (x << 2); x ^= (x >> 3); x ^= (x << 5); x ^= (x >> 7); x ^= (x * x); x ^= (x >> 11); return x;}
void dfs1(int u, int fa) {
  hsh[u] = C; :: fa[u] = fa;
  for(int v within G[u]) if(v != fa) dfs1(v, u), hsh[u] += shift(hsh[v]);
}
// vector<int> lis[N << 1]; map<ull, int> rk; int tot;
// 将 lis 改成平衡树
// struct Treap {
//   struct Node {int ls, rs, pri, fa, id, siz; } T[N << 1]; int rt, tot, bel[N << 1];
//   map<ull, int> mp; ull pval[N << 1];
//   void update(int x) {T[x].siz = 1 + T[T[x].ls].siz + T[T[x].rs].siz;}
//   int rank(int x) {
//     int ans = 0; x = bel[x];
//     while(x) {
//       if(T[T[x].fa].rs == x) ans += T[T[T[x].fa].ls].siz + 1;
//       x = T[x].fa;
//     } return ans + 1;
//   }
//   int compare(int x, int y) {
//     int n = lis[x].size(), m = lis[y].size();
//     For(i, 0, min(n, m) - 1) {
//       int a = rank(lis[x][i]), b = rank(lis[y][i]);
//       if(a < b) return -1; if(a > b) return 1;
//     } if(n == m) return 0; if(n < m) return -1; return 1;
//   }
//   void split(int rt, int id, int& L, int& R) {
//     if(!rt) {L = R = 0; return;} int tmp = 0;
//     if(compare(T[rt].id, id) == -1) L = rt, split(T[rt].rs, id, T[rt].rs, R), T[T[rt].rs].fa = L, update(L);
//     else R = rt, split(T[rt].ls, id, L, T[rt].ls), T[T[R].ls].fa = R, update(R);
//   }
//   int merge(int x, int y) {
//     if(!x || !y) return x | y;
//     if(T[x].pri > T[y].pri) {T[x].rs = merge(T[x].rs, y); T[T[x].rs].fa = x; return x;}
//     else {T[y].ls = merge(x, T[y].ls), T[T[y].ls].fa = y; return y;}
//   }
//   void insert(int id) {
//     if(mp.count(hsh[id])) return;
//     int p = ++tot; T[p] = {0, 0, rnd(), 0, id, 1};
//     mp[hsh[id]] = p; pval[p] = hsh[id];
//     int L, R; split(rt, id, L, R);
//     rt = merge(merge(L, p), R);
//   }
//   void print(int x) {
//     if(!x) return;
//     print(T[x].ls); rk[pval[x]] = ++::tot; print(T[x].rs);
//   }
// } tr;
// void dfs3(int u) {
//   for(int v within G[u]) dfs3(v), lis[u].emplace_back(v);
//   sort(lis[u].begin(), lis[u].end(), [&](int x, int y) {return tr.rank(x) < tr.rank(y);});
//   tr.insert(u);
// }
// void dfs4(int u) {
//   for(int v within G[u]) {
//     for(int w within G[u]) if(v != w) lis[v + n].emplace_back(w);
//     if(u != 1) lis[v + n].emplace_back(u + n);
//     tr.insert(v + n);
//   }
// }
// struct BIT {
//   int c[N << 1];
//   void update(int x, int v) { cerr << "update: " << x << ' ' << v << endl; while(x <= tot) c[x] += v, x += (x & -x);}
//   int query(int x) { cerr << x << endl; int s = 0; while(x) s += c[x], x -= (x & -x); return s;}
// } bit;
// 改成分块
// vector<pair<int, int> > Q[N]; int res[N], lim[N], op[N];
// void dfs5(int u) {
//   for(auto [x, id] within Q[u]) res[id] = n - bit.query((rk[op[x] ? hsh[op[x] + n] : hsh[x]]) + 1) + 1;
//   bit.update(rk[hsh[u]], -1);
//   for(int v within G[u]) {
//     op[u] = v, bit.update(rk[hsh[v + n]], 1); dfs5(v);
//     bit.update(rk[hsh[v + n]], -1);
//   } op[u] = 0;
// }
// 写不完了，复杂度应该是 (n \sqrt n \log n + n log^3n) /tuu
vector<pair<ull, vector<int> > > st[N]; int siz[N], son[N];
void dfs3(int u) {
  siz[u] = 1; son[u] = 0;
  for(int v within G[u]) if(v != fa[u])
    dfs3(v), siz[u] += siz[v], son[u] = (siz[v] > siz[son[u]] ? v : son[u]);
}
void solve(int u) {
  // cerr << "solve: " << u << endl;
  if(!son[u]) {st[u].emplace_back(make_pair(hsh[u], vector<int>{u})); return;}
  for(int v within G[u]) if(v != son[u] && v != fa[u]) solve(v);
  solve(son[u]); st[u] = st[son[u]];
  for(int v within G[u]) if(v != son[u] && v != fa[u]) {
    int len = st[v].size();
    ForDown(i, len - 1, 0) {
      map<ull, int> mp; int ln = st[u].size();
      For(i, 0, ln - 1) mp[st[u][i].first] = i;
      auto find = [&](ull hsh) { return mp.count(hsh) ? mp[hsh] : -1;};
      if(find(st[v][i].first) != -1) {
        int pos = find(st[v][i].first);
        for(int p within st[v][i].second) st[u][pos].second.emplace_back(p);
        continue;
      }
      int l = 0, r = st[u].size() - 1, ans = -1;
      auto check = [&](int x, int y) {
        vector<int> A = G[x], B = G[y];
        if(fa[x]) A.erase(std::find(A.begin(), A.end(), fa[x]));
        if(fa[y]) B.erase(std::find(B.begin(), B.end(), fa[y]));
        sort(A.begin(), A.end(), [&](int x, int y) {
          int a = find(hsh[x]);
          int b = find(hsh[y]); assert(a != -1 && b != -1);
          return a < b;
        });
        sort(B.begin(), B.end(), [&](int x, int y) {
          int a = find(hsh[x]);
          int b = find(hsh[y]); assert(a != -1 && b != -1);
          return a < b;
        });
        int n = A.size(), m = B.size();
        For(i, 0, min(n, m) - 1) {
          int a = find(hsh[A[i]]), b = find(hsh[B[i]]);
          if(a < b) return 1; if(a > b) return 0;
        } if(n > m) return 1; return 0;
      };
      while(l <= r) {
        int mid = (l + r) >> 1;
        if(check(st[u][mid].second[0], st[v][i].second[0])) l = (ans = mid) + 1;
        else r = mid - 1;
      }
      st[u].insert(st[u].begin() + ans + 1, st[v][i]); 
      // assert(ans <= lstpos); lstpos = ans;
    }
  } st[u].insert(st[u].begin(), make_pair(hsh[u], vector<int>{u}));
}
signed LJY() {
  freopen("industry.in", "r", stdin); freopen("industry.out", "w", stdout);
  TestCase = read();
  if(TestCase == 1) solve1(), exit(0);
  else if(TestCase == 2) solve2(), exit(0);
  n = read(); For(i, 1, n - 1) {
    int u = read(), v = read();
    G[u].emplace_back(v), G[v].emplace_back(u);
  } 
  m = read(); // cerr << m << endl;
  while(m--) {
    int s = read(), t = read(); read(), read(); int r = read();
    For(i, 1, n) st[i].clear(), hsh[i] = 0;
    dfs1(s, 0); dfs3(s); solve(s); int ans = 0;
    // cerr << "$$ :: $$" << endl;
    // For(i, 1, n) {
    //   cerr << "$$ " << i << endl;
    //   for(auto [x, y] within st[i]) {
    //     cerr << x << ": ";
    //     for(int p within y) cerr << p << ' '; cerr << endl; 
    //   }
    // }
    for(auto [x, y] within st[s]) {
      bool flg = 0; for(int p within y) if(p == t) {flg = 1; break;}
      if(flg) {if(ans + 1 <= r) {puts("1");} else puts("0"); break;}
      ans += y.size();
    }
    // cerr << "$$ :___: $$" << endl;
    
  }
  // dfs1(1, 0); dfs2(1); dfs3(1); dfs4(1); tr.print(tr.rt);
  // For(i, 1, n) cerr << hsh[i] << ' '; cerr << endl;
  // For(i, 2, n) cerr << hsh[i + n] << ' '; cerr << endl;
  // for(auto [x, y] within rk) cerr << x << ' ' << y << endl;
  // int m = read(); For(i, 1, m) {
  //   int s = read(), t = read(); read(); read(); lim[i] = read();
  //   Q[s].emplace_back(t, i);
  // } For(i, 1, n) bit.update(rk[hsh[i]], 1), op[i] = 0; dfs5(1);
  // For(i, 1, m) cerr << res[i] << ' '; cerr << endl;
  // For(i, 1, m) printf("%d\n", res[i] <= lim[i]);
}
// 退役了，怎么办呢。