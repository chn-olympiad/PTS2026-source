#include <bits/stdc++.h>
using namespace std;
using u32 = unsigned;
using i64 = long long;
using u64 = unsigned long long;
#define sz(x) ((int)(x).size())
#define tick (clock() * 1000 / CLOCKS_PER_SEC)

constexpr int N = 100005;
int cid, n, q;
vector<int> G[N];

namespace TT {
  int hei[N];
  void dfs(int u, int pu) {
    hei[u] = 1;
    for (int v : G[u]) {
      if (v == pu) continue;
      dfs(v, u);
      hei[u] = max(hei[u], hei[v] + 1);
    }
  }
  int ord[N], rnk[N];
  vector<int> con[N];
  int f[2005][2005];

  vector<int> tmp;
  bool findpath(int u, int pu, int t) {
    if (u == t) return tmp.emplace_back(u), 1;
    for (int v : G[u]) {
      if (v == pu) continue;
      if (findpath(v, u, t)) return tmp.emplace_back(u), 1;
    }
    return 0;
  }

  inline void solve() {
    for (int x = 1; x <= n; x++) {
      dfs(x, 0);
      for (int i = 1; i <= n; i++) ord[i] = i;
      sort(&ord[1], &ord[n + 1], [&](int u, int v) -> bool {
        return hei[u] < hei[v];
      });
      for (int i = 1; i <= n; i++) {
        int j = i + 1;
        while (j <= n && hei[ord[i]] == hei[ord[j]]) j++;
        j--; {
          for (int t = i; t <= j; t++) {
            int u = ord[t];
            con[u].clear();
            for (int v : G[u]) if (hei[v] < hei[u]) con[u].emplace_back(rnk[v]);
            sort(con[u].begin(), con[u].end(), greater<int>());
          }
          sort(&ord[i], &ord[j + 1], [&](int u, int v) -> bool {
            return con[u] < con[v];
          });
          rnk[ord[j]] = j;
          for (int t = j - 1; t >= i; t--) {
            if (con[ord[t]] != con[ord[t + 1]]) rnk[ord[t]] = t;
            else rnk[ord[t]] = rnk[ord[t + 1]];
          }
        } i = j;
      }
      for (int y = 1; y <= n; y++) f[x][y] = n - rnk[y] + 1;
    }
    while (q--) {
      int x, y, ox, oy, r;
      cin >> x >> y >> ox >> oy >> r;
      vector<int> X = {x}, Y = {y};
      if (ox || oy) {
        tmp.clear();
        findpath(x, 0, y);
      }
      if (ox) X = tmp;
      if (oy) Y = tmp;
      i64 cnt = 0;
      for (int u : X)
        for (int v : Y) cnt += (f[u][v] <= r);
      cout << cnt << "\n";
    }
  }
}
namespace Star {
  vector<int> tmp;
  int pt;
  inline int qf(int x, int y) {
    if (x == pt) {
      if (x == y) return 1;
      return 2;
    } else {
      if (x == y) return 1;
      if (y == pt) return 2;
      return 3;
    }
  }
  inline void solve() {
    for (int i = 1; i <= n; i++)
      if (sz(G[i]) == n - 1) pt = i;
    while (q--) {
      int x, y, ox, oy, r;
      cin >> x >> y >> ox >> oy >> r;
      vector<int> X = {x}, Y = {y};
      if (ox || oy) {
        tmp.clear();
        if (x == y) tmp.emplace_back(x);
        else {
          tmp.emplace_back(x);
          tmp.emplace_back(y);
          if (pt != x && pt != y) tmp.emplace_back(pt);
        }
      }
      if (ox) X = tmp;
      if (oy) Y = tmp;
      i64 cnt = 0;
      for (int u : X)
        for (int v : Y) cnt += (qf(u, v) <= r);
      cout << cnt << "\n";
    }
  }
}
namespace R1 {
  int dep[N], jp[20][N];
  void dfs(int u, int pu) {
    for (int v : G[u]) {
      if (v == pu) continue;
      dep[v] = dep[u] + 1;
      jp[0][v] = u;
      dfs(v, u);
    }
  }
  inline int glca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    for (int j = 19; j >= 0; j--) if ((dep[u] - dep[v]) >> j & 1) u = jp[j][u];
    if (u == v) return u;
    for (int j = 19; j >= 0; j--) if (jp[j][u] != jp[j][v]) u = jp[j][u], v = jp[j][v];
    return jp[0][u];
  }
  inline int gdis(int u, int v) {
    return dep[u] + dep[v] - 2 * dep[glca(u, v)];
  }
  inline void solve() {
    dfs(1, 0);
    for (int j = 1; j <= 19; j++)
      for (int i = 1; i <= n; i++) jp[j][i] = jp[j - 1][jp[j - 1][i]];
    while (q--) {
      int x, y, ox, oy, r;
      cin >> x >> y >> ox >> oy >> r;
      assert(r == 1);
      i64 cnt = 0;
      if (ox == 0 && oy == 0) cnt = (x == y);
      else if (ox == 1 && oy == 1) cnt = gdis(x, y) + 1;
      else cnt = 1;
      cout << cnt << "\n";
    }
  }
}
namespace R2 {
  inline void solve() {
  }
}

int main() {
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  cin >> cid >> n;
  for (int i = 1; i < n; i++) {
    int u, v;
    cin >> u >> v;
    G[u].emplace_back(v), G[v].emplace_back(u);
  }

  int pt = 0;
  for (int i = 1; i <= n; i++)
    if (sz(G[i]) == n - 1) pt = i;

  cin >> q;
  if (pt) Star::solve();
  else if (cid == 2) R1::solve();
  else if (cid == 3 || cid == 4) R2::solve();
  else TT::solve();
  return 0;
}

/*
DAY2 赛时状态 16:30(08:30) ~ 21:30(13:30)
- 16:36 读所有题
- T1
  - 我可以询问区间 mex，那么现有 0 才行，我们二分出 0 的位置，然后可以二分 1 的位置，以此类推，每时每刻都有一个最小区间 [l,r]，如果二分之前就是某个数，说明这些数都在区间中间，随便找一个位置放置即可。否则扩展区间，每次 O(n\log n) 次询问。
  - 但是我们只能做 O(n) 次询问啊。
  - 我们考虑倍增，这样 log 是差值，但是我们需要用一次询问确定当前数 i 在哪边。
  - 能不能融合到上一次询问？
    - 我们二分 0 的时候每次问前缀，这样最后一问就知道前缀 mex，就可以判断 1 的方向，然后每次问都包含反方向所有数的 mex 就可以判断下一个数的方向。
  - 特殊情况：假设 0 在最左边，则我们只需要问每个前缀即可。
    - 每次增加数倒着填入空为
  - 假设知道了 0 的位置。
    - 我们问前面的所有后缀和后面的所有前缀就足以每次二分出下一个数的位置了。
    - 这样 n+\log n 次询问 75pts
  - 我们考虑二分 0 是否可以避免？
    - 现在最坏情况是 B 性质，考虑 530124 怎么 6 次询问
    - 我们第一次肯定问非全局，则可能只能得到 0 不再某个区间的信息。
    - 如果我们问得是前缀或者后缀，则如果有 0 是不会浪费的！
  - 16:58 那么我们不用二分，直接按从所有后缀从长到段问就万是了
  - 16:58 感觉会 T1 了 开写。
- 17:11 通过 T1 下发数据，感觉没有问题
- 17:19 T2
  - 一个图每次选择一些点，反转他们完全图的边的状态
  - 部分分 n\le 18，则总共操作 18 选 k，最大 48620 可以高斯消元。
    - 16pts
  - 对于 k=3，我们考虑每个点都取到奇偶性最大值
    - 12pts
  - 考虑根据度数分析，我们首先
  - 图论异或相关，感觉奇偶性需要考虑
    - 若 k 是奇数，则每次操作无法改变度数的奇偶性，猜测一定可以做到
  - 输出发现并不满足能取到最大值
- 17:51 没有思路，我们先看看 T3
  - 18:05 这时啥亚
  - 深度马？我改称只传递到父节点是不是也是一样的？
  - 写一下暴力看看
  - 我们可以用 string，换根 DP 求出所有子树和子树补的答案。
  - r<=2 应该可以暴力讨论，
- 18:32 不行了，感觉 T2 应该是要比 T3 简单的，
- 18:36 上厕所
- 我们继续拼 T4 的分数
  - 19:22 写了 T4 暴力，发现改成比较深度也是正确的。这个很自然，我们模拟展开的过程，第一个元素是走最长链，如果第一个元素一样，我们把其内部一层全都往外复制则一样的部分会抵消掉。
  - 对于菊花图，排名已知直接求解。
  - 对于 r=1 只有根节点排名才是 1。
  - 19:48 现在已经有 24pts
- 19:49 回来拼 T2 部分分
  - 对于 k=3，不断操作度数 >=2 的点，每次操作增加一条边。
  - 20:12 这样 12pts
  - 对于 n <= 18 我们对所有边高斯消元，总共 153 条边，我们首先枚举所有可能的操作集合，然后用线性集找到 153 个线性无关的操作，然后用线性机直接操作即可。
  - 20:38 发现线性基有问题，最后还需要解方程最大化自由元的 1 数量，我们直接不解了
  - 20:48 写完线性基，果然过不了，但是 k 是偶数的情况是可以通过的，是不是这样一定满秩？

*/