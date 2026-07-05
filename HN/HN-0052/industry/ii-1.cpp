// g++ -std=c++14 -Wall -O2 -fsanitize=address,undefined -o industry industry.cpp && ./industry
#include <bits/stdc++.h>

// #define int int64_t

const int kMaxN = 1e5 + 5;

int cid, n, q;
std::vector<int> G[kMaxN];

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

void dickdreamer() {
  std::cin >> cid >> n;
  for (int i = 1; i < n; ++i) {
    int u, v;
    std::cin >> u >> v;
    G[u].emplace_back(v), G[v].emplace_back(u);
  }
  std::cin >> q;
  if (n <= 2000) Sub1::solve();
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