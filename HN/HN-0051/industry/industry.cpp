#include <algorithm>
#include <bitset>
#include <cassert>
#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <queue>

using namespace std;
using LL = long long;
using PII = pair<int, int>;
mt19937 Rand(chrono::steady_clock().now().time_since_epoch().count());
constexpr int kN = 1e5 + 1, kP = 777777677, kM = 3 * kN;
const int kB = Rand() % kP;

int Tc, n, q;
vector<int> e[kN];

namespace Brute {
int fa[kN][20], dep[kN];
void Dfs(int x, int f) {
  dep[x] = dep[f] + 1;
  fa[x][0] = f;
  for (int d = 1; d < 20; d++)
    fa[x][d] = fa[fa[x][d - 1]][d - 1];
  for (auto v : e[x])
    v != f && (Dfs(v, x), 0);
}
int Anc(int x, int h) {
  for (int d = 0; d < 20; d++)
    (h >> d & 1) && (x = fa[x][d]);
  return x;
}
int LCA(int x, int y) {
  dep[x] < dep[y] && (swap(x, y), 0);
  x = Anc(x, dep[x] - dep[y]);
  if (x == y)  return x;
  for (int d = 19; d >= 0; d--) {
    if (fa[x][d] != fa[y][d])
      x = fa[x][d], y = fa[y][d];
  }
  return fa[x][0];
}
int Dis(int x, int y) { return dep[x] + dep[y] - 2 * dep[LCA(x, y)]; }
}

int rk[kM], tot, ind[kM];
vector<int> bl[kM], set[kM], hsh[kM];

void Init(int x, int fa) {
  if (x != 1) {
    (fa != 1) && (bl[fa + n].push_back(x + n), ind[x + n]++);
    bl[x].push_back(fa), ind[fa]++;
  }
  for (auto v : e[x])
    v != fa && (Init(v, x), 0);
}

int Find(int x, int y, int len) {
  int l = 0, r = len - 1, ans = len;
  for (int mid; l <= r;) {
    mid = (l + r) / 2;
    if (hsh[x][mid] != hsh[y][mid])
      r = mid - 1, ans = mid;
    else
      l = mid + 1;
  }
  return ans;
}

struct Int {
  int x;
  bool operator>(const Int Y) const {
    int y = Y.x, len = min(hsh[x].size(), hsh[y].size()), ans = Find(x, y, len);
    return ans == len ? (hsh[x].size() < hsh[y].size()) : (set[x][ans] < set[y][ans]);
  }
  bool operator<(const Int Y) const {
    int y = Y.x, len = min(hsh[x].size(), hsh[y].size()), ans = Find(x, y, len);
    return ans == len ? (hsh[x].size() > hsh[y].size()) : (set[x][ans] > set[y][ans]);
  }
};
priority_queue<Int> que;

priority_queue<PII> pq;
bool Search(int x, int y, int r) {
  int Rank = 1, tot = 1, lst = 1;
  for (; !pq.empty(); pq.pop());
  for (auto v : e[x]) {
    int nxt = v + (Brute::dep[v] < Brute::dep[x] ? n : 0);
    pq.emplace(rk[nxt], nxt);
    // cerr << rk[nxt] << ' ' << nxt << '\n';
  }
  for (; !pq.empty();) {
    auto [val, id] = pq.top();
    // cout << val << ' ' << id << '\n';
    pq.pop(), tot++;
    val != lst && (Rank = tot);
    if (Rank > r)  return 0;
    int u = (id - 1) % n + 1, op = id - u;
    if (u == y)  return 1;
    for (auto v : e[u]) {
      if ((Brute::dep[v] < Brute::dep[u]) != op / n)  continue;
      int nxt = v + op;
      pq.emplace(rk[nxt], nxt);
    }
  }
  assert(tot == n);
  // cerr << 1;
  // assert(0);
  return 1;
}

void Solve() {
  Init(1, 0);
  for (int i = 1; i <= 2 * n; i++) {
    if (i != n + 1 && ind[i] == 0)
      que.push({i}), set[i] = hsh[i] = {0};
  }
  for (int lst = 0; !que.empty();) {
    int x = que.top().x;
    que.pop(), tot++;
    if (lst != 0)
      rk[x] = (Int{lst} > Int{x} ? tot : rk[lst]);
    else
      rk[x] = tot;

    for (auto v : bl[x]) {
      set[v].push_back(rk[x]);
      if ((--ind[v]) == 0) {
        set[v].push_back(0), reverse(set[v].begin(), set[v].end());
        hsh[v].resize(set[v].size(), 0);
        for (int i = 1; i < set[v].size(); i++)
          hsh[v][i] = (1ll * kB * hsh[v][i - 1] + set[v][i]) % kP;
        que.push({v});
      }
    }
  }
  assert(tot == 2 * n - 1);
  // for (int i = 1; i <= 2 * n; i++)
  //   cout << rk[i] << ' ';
  // cout << '\n';

  Brute::Dfs(1, 0);
  for (int s, t, ox, oy, r; q--;) {
    cin >> s >> t >> ox >> oy >> r;
    cout << Search(s, t, r) << '\n';
  }
}


int main() {
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
  cin.tie(0)->sync_with_stdio(0);
  cin >> Tc >> n;
  for (int i = 1, u, v; i < n; i++) {
    cin >> u >> v;
    e[u].push_back(v), e[v].push_back(u);
  }
  cin >> q;
  if (Tc == 1) {
    using namespace Brute;
    int rt = 0;
    for (int i = 1; i <= n; i++)
      e[i].size() == n - 1 && (rt = i);
    Dfs(rt, 0);
    vector<int> ch, X, Y;
    for (int s, t, ox, oy, r; q--;) {
      cin >> s >> t >> ox >> oy >> r;
      if (s == t)  ch = {s};
      else if (s == rt || t == rt)  ch = {s, t};
      else  ch = {s, t, rt};
      X = (ox ? ch : vector<int>{s});
      Y = (oy ? ch : vector<int>{t});
      int ans = 0;
      for (auto x : X) {
        for (auto y : Y)
          ans += Dis(x, y) < r;
      }
      cout << ans << '\n';
    }
    return 0;
  }
  if (Tc == 2) {
    using namespace Brute;
    Dfs(1, 0);
    for (int s, t, ox, oy, r; q--;) {
      cin >> s >> t >> ox >> oy >> r;
      if (r == 1) {
        if (ox == 0 && oy == 0)
          cout << (s == t) << '\n';
        else if (ox == 1 && oy == 1)
          cout << Dis(s, t) + 1 << '\n';
        else
          cout << "1\n";
        continue;
      }
    }
    return 0;
  } 

  Solve();
  return 0;
}