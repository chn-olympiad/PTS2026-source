#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

int cid, T;

void init(int cid, int T) {
  ::cid = cid;
  ::T = T;
}

const int N = 507, M = N * N;

int solve(int orig, int lim, int k) {
  vector<int> vis(lim + 1);
  function<void(int)> dfs = [&](int x) {
    if (vis[x]) return;
    vis[x] = 1;
    for (int a = 0; a <= x && a <= k; ++a) if (x - a + k - a <= lim)
      dfs(x - a + k - a);
  };
  dfs(orig);
  for (int i = lim; ~i; --i) if (vis[i]) return i;
  assert(0);
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
  static int mat[N][N];
  memset(mat, 0, sizeof(mat));
  for (int i = 0; i < m; ++i) mat[u[i]][v[i]] = 1;
  int qcnt = 0;
  auto myinv = [&](vector<int> nodes) {
    // cerr << "{ ";
    // for (int x : nodes) cerr << x << " ";
    // cerr << "}\n";
    assert(nodes.size() == k);
    ++qcnt;
    for (int x : nodes) for (int y : nodes) if (x < y) mat[x][y] ^= 1;
    invert(nodes);
  };
  static int deg[N];
  memset(deg, 0, sizeof(deg));
  for (int i = 0; i < m; ++i) ++deg[u[i]], ++deg[v[i]];
  int ans = 0;
  for (int i = 1; i <= n; ++i) {
    int tmp;
    ans += (tmp = solve(deg[i], n - 1, k - 1));
  }
  ans /= 2;
  int tk = k * (k - 1) / 2;
  if (tk % 2 == 0 && (m & 1) != (ans & 1)) --ans;
  int flag = 1;
  for (int i = 1; i <= n; ++i)
    flag &= (deg[i] & 1);
  if (tk % 2 == 0 && flag) ans -= 2;
  report(ans);
  if (k == 3) {
    for (int i = 1; i <= n; ++i) {
      vector<int> non;
      for (int j = 1; j <= n; ++j) if (i != j && !mat[min(i, j)][max(i, j)])
        non.emplace_back(j);
      for (int j = 0; j + 1 < non.size(); j += 2)
        myinv(vector<int>({i, non[j], non[j + 1]}));
    }
    int cnt = 0;
    for (int i = n - 2; i <= n; ++i)
      for (int j = i + 1; j <= n; ++j)
        cnt += mat[i][j];
    if (cnt <= 1) myinv(vector<int>({n - 2, n - 1, n}));
    int rel = 0;
    for (int i = 1; i <= n; ++i) rel += accumulate(mat[i] + i + 1, mat[i] + n + 1, 0);
  }
  // else {
  //   // vector<vector<int>> way;
  //   for (int cas = 1; cas <= 10; ++cas) {
  //     for (int i = 1; i <= n; ++i) {
  //       vector<int> val, ord;
  //       for (int j = 1; j <= n; ++j) if (i != j)
  //         val.emplace_back(mat[min(i, j)][max(i, j)]),
  //         ord.emplace_back(j);
  //       int lim = n - 1, w = k - 1;
  //       vector<int> pre(lim + 1, -1);
  //       function<void(int)> dfs = [&](int x) {
  //         for (int a = 0; a <= x && a <= w; ++a) {
  //           int to = x + w - 2 * a;
  //           if (to <= lim && w - a <= lim - x && pre[to] == -1) {
  //             pre[to] = x;
  //             dfs(to);
  //           }
  //         }
  //       };
  //       int dg = 0;
  //       for (int j = 1; j <= n; ++j) if (i != j) dg += mat[min(i, j)][max(i, j)];
  //       pre[dg] = 0;
  //       dfs(dg);
  //       int mx = 0;
  //       for (int x = lim; ~x; --x) if (~pre[x]) {
  //         mx = x;
  //         break;
  //       }
  //       vector<int> path;
  //       while (mx != dg) path.emplace_back(mx), mx = pre[mx];
  //       path.emplace_back(dg);
  //       reverse(path.begin(), path.end());
  //       // cerr << "cur=" << i << endl;
  //       for (int j = 0; j + 1 < path.size(); ++j) {
  //         int cur = path[j], nxt = path[j + 1];
  //         // assert(cur == accumulate(val.begin(), val.end(), 0));
  //         // cerr << -(nxt - cur - w) << endl;
  //         int a = -(nxt - cur - w) / 2;
  //         vector<int> chs;
  //         int cnt1 = a, cnt2 = w - a;
  //         // assert(n - 1 - cur >= cnt2);
  //         // cerr << cnt1 << " " << cnt2 << endl;
  //         for (int p = 0; p < lim && cnt1; ++p) if (val[p]) chs.emplace_back(p), --cnt1;
  //         for (int p = 0; p < lim && cnt2; ++p) if (!val[p]) chs.emplace_back(p), --cnt2;
  //         // cerr << cnt1 << " " << cnt2 << endl;
  //         // assert(!cnt1 && !cnt2);
  //         for (int x : chs) val[x] ^= 1;
  //         for (int &x : chs) x = ord[x];
  //         chs.emplace_back(i);
  //         myinv(chs);
  //       }
  //     }
  //   }
  //   int rel = 0;
  //   for (int i = 1; i <= n; ++i) rel += accumulate(mat[i] + i + 1, mat[i] + n + 1, 0);
  //   cerr << "rel=" << rel << endl;
  // }
}