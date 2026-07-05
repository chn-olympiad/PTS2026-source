#include <bits/stdc++.h>

namespace Solution {
using i64 = int64_t;
using u64 = uint64_t;
#ifdef LOCAL
#define inf std::cin
#define ouf std::cout
#else
std::ifstream ifs("industry.in");
std::ofstream ofs("industry.out");
#define inf ifs
#define ouf ofs
#endif

template <typename T>
T max(T x, T y) { return x < y ? y : x; }
 
static constexpr int N = 2e3 + 5, L = 22;
int c;
int n, u[N], v[N], m, dist[N], w[N], anc[N][21], dep[N]; //, linkDist[N];
bool vis[N];
// int f[L][N][N], g[N][L];
std::vector<int> g1[N];
// std::vector<int> path[N];

void dfs(int x, int fa) {
  dist[x] = 1;
  anc[x][0] = fa;
  for (int y : g1[x]) {
    if (y == fa) continue;
    dep[y] = dep[x] + 1;
    dfs(y, x);
    dist[x] = max(dist[x], dist[y] + 1);
  }
}

// void init() {

// }

// void calLink(int x, int fa, int tp) {
//   g[x][tp] = 0;
//   f[tp][x][1] = dist[x];
//   for (int y : g1[x]) {
//     if (y == fa) continue;
//     if (w[x] == w[fa]) {
//       calLink(y, x, x);
//       g[x][tp] += f[tp][y][1];
//     } else {
//       calLink(y, x, tp);
//       g[x][tp] = g[y][tp];
//     }
//   }
// }

// void dp(int x, int rt) {
//   // if (
// }

void main() {
  inf >> c >> n;
  for (int i = 1; i < n; ++i) {
    inf >> u[i] >> v[i];
    g1[u[i]].push_back(v[i]);
    g1[v[i]].push_back(u[i]);
    // ch[i] = u[i];
  }
  inf >> m;
  for (int i = 1, s, t, ox, oy, r; i <= m; ++i) {
    inf >> s >> t >> ox >> oy >> r;

    dep[s] = 0;
    for (int j = 1; j <= n; ++j) dist[j] = 0;
    dfs(s, -1);
    std::vector<std::pair<int, int>> wd;
    for (int j = 1; j <= n; ++j) wd.emplace_back(dist[j], j);
    std::sort(wd.begin(), wd.end(), std::greater<std::pair<int, int>> {});
    int lst = -1, cur = 1, cnt = 0;
    for (auto i : wd) {
      int rnk = cnt + 1;
      if (i.first != lst) {
        cnt += cur;
        cur = 1;
      } else {
        ++cur;
      }
      lst = i.first;
      if (i.second == t) {
        if (rnk <= r) ouf << 1 << '\n';
        else ouf << 0 << '\n';
        break;
      }
    }
    // // cons(s);
    // int prevCnt = 0, cnt = 0;
    // for (int j = n; j >= 1; --j) {
    //   for (int k = 1; k <= n; ++k) {
    //     if (dist[k] == j) {
    //       ++cnt;
    //       w[k] = n - prevCnt - j + 1;
    //     }
    //   }
    //   prevCnt += cnt - 1;
    // }
    // // temp
    // if (w[t] <= r) ouf << 1 << '\n';
    // else ouf << 0 << '\n';
  }
}
}

int main() {
  std::cin.tie(nullptr)->sync_with_stdio(false);
  Solution::main();
  return 0;
}
