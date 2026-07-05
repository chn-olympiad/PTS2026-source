#include <bits/stdc++.h>
using namespace std;

const int P = 998244353;
const int MXN = 5005;
int N, inv[MXN];
int prb[MXN][MXN], ans, siz[MXN];
vector<int> adj[MXN];

template<typename Iter>
void solve(Iter l, Iter r, int* p, vector<int> cur, int sh) {
  if (r - l == 1) {
    int q(*l);
    for (int i(1); i <= siz[q]; ++i) {
      if (!prb[q][i]) continue;
      for (int j(0); j != cur.size(); ++j) {
        int t(cur[j] * 1LL * prb[q][i] % P * inv[i + j + sh] % P * i % P);
        p[i + 1] = (p[i + 1] + t) % P;
        ans = (ans + (P - t) * 1LL * siz[q]) % P;
      }
    }
    return;
  }
  Iter m(l + (r - l) / 2);
  vector<int> nxt = cur;
  int nsh(sh);
  for (Iter it(m); it != r; ++it) {
    int q(*it);
    if (siz[q] == 1) {
      ++nsh;
      continue;
    }
    vector<int> tmp(nxt.size() - 1 + siz[q] + 1);
    for (int j(1); j <= siz[q]; ++j) {
      if (!prb[q][j]) continue;
      for (int i(0); i != nxt.size(); ++i)
        tmp[i + j] = (tmp[i + j] + nxt[i] * 1LL * prb[q][j]) % P;
    }
    nxt.swap(tmp);
  }
  solve(l, m, p, nxt, nsh);
  nxt = cur;
  nsh = sh;
  for (Iter it(l); it != m; ++it) {
    int q(*it);
    if (siz[q] == 1) {
      ++nsh;
      continue;
    }
    vector<int> tmp(nxt.size() - 1 + siz[q] + 1);
    for (int j(1); j <= siz[q]; ++j) {
      if (!prb[q][j]) continue;
      for (int i(0); i != nxt.size(); ++i)
        tmp[i + j] = (tmp[i + j] + nxt[i] * 1LL * prb[q][j]) % P;
    }
    nxt.swap(tmp);
  }
  solve(m, r, p, nxt, nsh);
}

void solve(int p, int f) {
  if (~f) adj[p].erase(find(adj[p].begin(), adj[p].end(), f));
  siz[p] = 1;
  if (adj[p].empty()) {
    prb[p][1] = 1;
    return;
  }
  for (int q : adj[p]) solve(q, p), siz[p] += siz[q];
  fill_n(prb[p] + 1, siz[p], 0);
  solve(adj[p].begin(), adj[p].end(), prb[p], {1}, 0);
}

void work() {
  cin >> N;
  for (int i(0); i != N; ++i) adj[i].clear();
  for (int i(1), x(0), y(0); i != N; ++i)
    cin >> x >> y, --x, --y, adj[x].push_back(y), adj[y].push_back(x);
  inv[1] = 1;
  for (int i(2); i <= N; ++i)
    inv[i] = inv[P % i] * 1LL * (P - P / i) % P;
  ans = (P - N) % P;
  solve(0, -1);
  for (int i(0); i != N; ++i) ans = (ans + siz[i]) % P;
  cout << ans << '\n';
}

int main() {
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  cin.tie(nullptr)->sync_with_stdio(false);
  int dataid(0), T(0);
  for (cin >> dataid >> T; T--;) work();
  return 0;
}
