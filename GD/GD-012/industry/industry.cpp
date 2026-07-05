#include <bits/stdc++.h>
using namespace std;

const int MXN = 100005;
int dataid;
int dep[MXN], fa[MXN];
int N, Q, R, ans[MXN], ork[MXN];
vector<int> adj[MXN], qid[MXN];
int lb[MXN];

void pre(int p, int f) {
  fa[p] = f;
  dep[p] = dep[f] + 1;
  int x(lb[f]);
  int y(lb[x]);
  lb[p] = (dep[f] - dep[x] == dep[x] - dep[y] ? y : f);
  for (int q : adj[p])
    if (q != f) pre(q, p);
}

int lca(int x, int y) {
  if (dep[x] < dep[y]) swap(x, y);
  while (dep[x] > dep[y])
    if (dep[lb[x]] >= dep[y]) x = lb[x];
    else x = fa[x];
  while (x != y)
    if (lb[x] == lb[y]) x = fa[x], y = fa[y];
    else x = lb[x], y = lb[y];
  return x;
}

struct Query {
  int s, t, os, ot, r;
} qs[MXN];

namespace ROOT {

void dfs(int p, int f) {
  fa[p] = f;
  if (dep[p] > dep[R]) R = p;
  for (int q : adj[p])
    if (q ^ f) dep[q] = dep[p] + 1, dfs(q, p);
}
void work() {
  dfs(0, -1);
  dep[R] = 0, dfs(R, -1);
  for (int t(dep[R] / 2); t--;) R = fa[R];
}

} // namespace ROOT

namespace RANK {

const int MXD = MXN * 18;
int deg[MXN], rt[MXN], ncnt;
unsigned pval[MXN];
struct Node {
  int ls, rs, sum;
  unsigned hsum;
} node[MXD];

void add(int &p, int l, int r, int k) {
  if (!p) p = ++ncnt;
  Node& t(node[p]);
  ++t.sum, t.hsum += pval[k];
  if (r - l == 1) return;
  int m((l + r) >> 1);
  if (k < m) add(t.ls, l, m, k);
  else add(t.rs, m, r, k);
}

void merge(int &p, int q, int l, int r) {
  if (!p || !q) {
    p += q;
    return;
  }
  Node &np = node[p], &nq = node[q];
  np.sum += nq.sum, np.hsum += nq.hsum;
  if (r - l == 1) return;
  int m((l + r) >> 1);
  merge(np.ls, nq.ls, l, m);
  merge(np.rs, nq.rs, m, r);
}

bool tcomp(int p, int q, int l, int r) {
  Node &np = node[p], &nq = node[q];
  if (r - l == 1) return np.sum < nq.sum;
  int m((l + r) >> 1);
  if (node[np.rs].hsum != node[nq.rs].hsum)
    return tcomp(np.rs, nq.rs, m, r);
  return tcomp(np.ls, nq.ls, l, m);
}

inline bool comp(int x, int y) {
  if (x == R) return false;
  if (y == R) return x != y;
  return tcomp(rt[x], rt[y], 0, N);
}

void work() {
  mt19937 rnd(random_device{}());
  for (int i(0); i != N; ++i) pval[i] = rnd();
  memset(ork, -1, sizeof ork);
  int k(0), id(0);
  vector<int> ths;
  for (int i(0); i != N; ++i) deg[i] = adj[i].size();
  for (int i(0); i != N; ++i) if (deg[i] == 1) ths.push_back(i);
  while (!ths.empty()) {
    sort(ths.begin(), ths.end(), comp);
    for (int i(0); i != ths.size(); ++i, ++id) {
      if (!i || comp(ths[i - 1], ths[i])) k = id;
      ork[ths[i]] = k;
    }
    vector<int> nxt;
    for (int x : ths) {
      int f(-1);
      for (int y : adj[x]) {
        --deg[y];
        if (ork[y] == -1) assert(f == -1), f = y;
      }
      deg[x] = 0;
      add(rt[x], 0, N, ork[x]);
      if (f == -1) continue;
      merge(rt[f], rt[x], 0, N);
      if (deg[f] == 1) nxt.push_back(f);
    }
    ths.swap(nxt);
  }
}

} // namespace RANK

namespace ANSWER {

struct BIT {
  int sum[MXN];
  void add(int p, int x) {
    for (++p; p <= N; p += p & -p) sum[p] += x;
  }
  int query(int p) const {
    int s(0);
    for (++p; p; p -= p & -p) s += sum[p];
    return s;
  }
} bit;

bool instk[MXN];

void answer(int p, int f) {
  instk[p] = true;
  bit.add(ork[p], -1);
  auto calc = [&](int q) {
    if (instk[q]) return N - (dep[p] - dep[q]);
    return bit.query(ork[q]);
  };
  for (int qi : qid[p]) {
    auto& qu = qs[qi];
    int q(qu.t);
    if (!qu.ot) {
      ans[qi] += (calc(qu.t) >= N - qu.r + 1);
    } else {
      auto answer_path = [&](int q) {
        int a(lca(p, q));
        if (calc(a) >= N - qu.r + 1) {
          ans[qi] += dep[p] - dep[a] + 1;
          int x(q);
          while (x != a && calc(x) < N - qu.r + 1) {
            int y(lb[x]);
            if (dep[y] <= dep[a] || calc(y) >= N - qu.r + 1)
              x = fa[x];
            else
              x = y;
          }
          ans[qi] += dep[x] - dep[a];
        } else {
          int x(p);
          while (x != a && calc(x) >= N - qu.r + 1) {
            int y(lb[x]);
            if (dep[y] <= dep[a] || calc(y) < N - qu.r + 1)
              x = fa[x];
            else
              x = y;
          }
          ans[qi] += dep[p] - dep[x];
        }
      };
      answer_path(qu.s), answer_path(qu.t);
      --ans[qi];
    }
  }
  for (int q : adj[p])
    if (q != f) answer(q, p);
  instk[p] = false;
  bit.add(ork[p], 1);
}

void work() {
  for (int i(0); i != N; ++i) bit.add(ork[i], 1);
  answer(R, -1);
}

} // namespace ANSWER

namespace SUB1 {

void work() {
  int heart(-1);
  for (int i(0); i != N; ++i) if (adj[i].size() == N - 1) heart = i;
  for (int s(0), t(0), os(0), ot(0), r(0); Q--;) {
    cin >> s >> t >> os >> ot >> r, --s, --t;
    vector<int> sp, tp;
    sp.push_back(s);
    if (os && t != s) {
      sp.push_back(t);
      if (s != heart && t != heart) sp.push_back(heart);
    }
    tp.push_back(t);
    if (ot && s != t) {
      tp.push_back(s);
      if (s != heart && t != heart) tp.push_back(heart);
    }
    int a(0);
    for (int x : sp) {
      for (int y : tp) {
        if (x == y) {
          ++a;
          continue;
        }
        int k(-1);
        if (x == heart) {
          if (y == heart) k = 1;
          else k = 2;
        } else {
          if (y == heart) k = 2;
          else k = 3;
        }
        a += (k <= r);
      }
    }
    cout << a << '\n';
  }
}

} // namespace SUB1

namespace SUB2 {

void work() {
  pre(0, N);
  for (int s(0), t(0), os(0), ot(0), r(0); Q--;) {
    cin >> s >> t >> os >> ot >> r, --s, --t;
    if (os) {
      if (ot) {
        cout << dep[s] + dep[t] - dep[lca(s, t)] * 2 + 1 << '\n';
      } else {
        cout << "1\n";
      }
    } else {
      if (ot) {
        cout << "1\n";
      } else {
        cout << (s == t) << '\n';
      }
    }
  }
}

} // namespace SUB2

int main() {
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
  cin.tie(nullptr)->sync_with_stdio(false);
  cin >> dataid;
  cin >> N;
  for (int i(1), x(0), y(0); i != N; ++i)
    cin >> x >> y, --x, --y, adj[x].push_back(y), adj[y].push_back(x);
  cin >> Q;
  if (dataid == 1) return SUB1::work(), 0;
  if (dataid == 2) return SUB2::work(), 0;
  ROOT::work();
  dep[N] = 0, pre(R, N);
  for (int i(0); i != Q; ++i) {
    auto &q = qs[i];
    cin >> q.s >> q.t >> q.os >> q.ot >> q.r;
    --q.s, --q.t;
    if (!q.os) {
      qid[q.s].push_back(i);
    } else {
      int x(q.s), y(q.t);
      if (dep[x] < dep[y]) swap(x, y);
      while (dep[x] != dep[y]) {
        qid[x].push_back(i);
        x = fa[x];
      }
      while (x != y) {
        qid[x].push_back(i);
        qid[y].push_back(i);
        x = fa[x];
        y = fa[y];
      }
      qid[x].push_back(i);
    }
  }
  RANK::work();
  ANSWER::work();
  for (int i(0); i != Q; ++i) cout << ans[i] << '\n';
  return 0;
}
