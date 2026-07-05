#include <bits/stdc++.h>
using namespace std;
using u32 = unsigned;
using i64 = long long;
using u64 = unsigned long long;
#define sz(x) ((int)(x).size())
#define tick (clock() * 1000 / CLOCKS_PER_SEC)
mt19937_64 MT(chrono::system_clock::now().time_since_epoch().count());
inline i64 MTin(i64 l, i64 r) { return l + (i64)(MT() % (u64)(r - l + 1)); }

constexpr int P = 998244353;
constexpr int ma(int x, int y) { return (x += y) >= P ? (x -= P) : x; }
constexpr int ms(int x, int y) { return (x -= y)  < 0 ? (x += P) : x; }
constexpr int &minc(int &x, int y) { return (x += y) >= P ? (x -= P) : x; }
constexpr int &mdec(int &x, int y) { return (x -= y)  < 0 ? (x += P) : x; }
inline int mpow(int n, u64 k, const int &P) {
  int res = 1;
  for (; k; k >>= 1, n = (i64)n * n % P) if (k & 1) res = (i64)res * n % P;
  return res;
}
int inv[1000005];
inline void init_inv() {
  inv[1] = 1;
  for (int i = 2; i < 1000005; i++) inv[i] = (i64)(P - P / i) * inv[P % i] % P;
}

constexpr int N = 5005;
int cid, T, n;
vector<int> G[N];
int siz[N], hei[N];
vector<int> f[N];
int ans;
inline vector<int> conv(const vector<int> &A, const vector<int> &B) {
  vector<int> C(sz(A) + sz(B) - 1, 0);
  for (int i = 0; i < sz(A); i++)
    for (int j = 0; j < sz(B); j++) minc(C[i + j], (i64)A[i] * B[j] % P);
  return C;
}

void dfs(int u, int pu) {
  if (sz(G[u]) - (pu != 0) == 0) { // 叶子
    hei[u] = 1;
    siz[u] = 1;
    f[u] = {0, 1};
  } else {
    hei[u] = 1;
    siz[u] = 1;
    vector<int> ch;
    for (int v : G[u]) {
      if (v == pu) continue;
      dfs(v, u);
      ch.emplace_back(v);
      hei[u] = max(hei[u], hei[v] + 1);
      siz[u] += siz[v];
    }
    f[u].assign(hei[u] + 1, 0);
    
    auto dfs = [&](const auto &self, int l, int r, const vector<int> &up) -> void {
      // cerr << "dfs " << l << " " << r << "\n";
      if (l == r) {
        // cerr << "    1:";
        // for (int i = 0; i <= hei[ch[l]]; i++) cerr << f[ch[l]][i] << " ";
        // cerr << "\n";
        // cerr << "    2:";
        // for (int j = 0; j < sz(up); j++) cerr << up[j] << " ";
        // cerr << "\n";
        for (int i = 0; i <= hei[ch[l]]; i++)
          for (int j = 0; j < sz(up); j++) {
            minc(f[u][i + 1], (i64)f[ch[l]][i] * up[j] % P * i % P * inv[j + i] % P);
            mdec(ans, (i64)f[ch[l]][i] * up[j] % P * i % P * inv[j + i] % P * siz[ch[l]] % P);
          }
        return;
      }
      int sum = 0;
      for (int i = l; i <= r; i++) sum += siz[ch[i]];
      int best = (int)1E9, mid = 0;
      int cur = 0;
      for (int i = l; i <= r; i++) {
        cur += siz[ch[i]];
        if (abs(sum - cur - cur) < best) best = abs(sum - cur - cur), mid = i;
      }
      vector<int> L = up, R = up;
      for (int i = l; i <= mid; i++) L = conv(L, f[ch[i]]);
      for (int i = mid + 1; i <= r; i++) R = conv(R, f[ch[i]]);
      self(self, l, mid, R);
      self(self, mid + 1, r, L);
    };
    vector<int> up = {1};
    dfs(dfs, 0, sz(ch) - 1, up);
  }
  // cerr << "finish " << u << " : ";
  // for (int i = 0; i <= hei[u]; i++) cerr << f[u][i] << " ";
  // cerr << "\n";
}
inline void solve() {
  cin >> n;
  for (int i = 1; i <= n; i++) G[i].clear();
  for (int i = 1; i < n; i++) {
    int u, v;
    cin >> u >> v;
    G[u].emplace_back(v), G[v].emplace_back(u);
  }
  ans = 0;
  dfs(1, 0);
  for (int i = 2; i <= n; i++) minc(ans, siz[i]);
  cout << ans << "\n";
}
int main() {
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  init_inv();
  // cerr << (i64)inv[1234] * 1234 % P << "\n" << flush;
  cin >> cid >> T;
  while (T--) solve();
  // cerr << tick << "\n" << flush;
  return 0;
}
// g++ recollector.cpp -std=gnu++14 -O2 -static

/*
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

*/

/*
2026 省选赛时状态 08:30 ~ 13:30
- 08:21 解压缩
- 08:31 读所有题，T1 应该是树形 DP，T2 构造，T3 构造，都没有思路，但是 T1 应该是签到题，我们现做 T1。
- 想 T1
  - 考虑树形 DP，设 f[u][i] 表示 u 节点子树所在重链长度为 i 的概率
  - 每个节点和每个祖先轻边做 1 的贡献，期望线性性摊到每个这样的点边对上，我们求每条边是轻边的概率乘以子树大小。
  - 我们简单容斥以下计算 "所有边乘以子树大小" 减去 "每个重边的概率乘以子树大小"
  - 我们 DP 只能传递名重链长度的概率，不太好计算
  - 那么合并 u 和自节点 v 的时候
    - f[u][i] 表示节点 u 已经确定重链长度为 i 的概率
    - g[u][i] 表示节点 u 还没有确定重链，其他子树重链长度之和为 i 的概率
    - h[u][i] 表示节点 u 已经确定重链长度为 i 的期望重子树大小。
  - 09:08 果然公式推错了，开始 debug
    - 09:15 哦哦哦 长度应该是 i-1
  - 09:25 发现公式就是错的
    - 若干个方式选出一个重链的概率是每一步缩减的概率乘积
  - 09:28 1h 逆风开局，我们不慌，现专注高定 T1
    - 考虑怎么 DP 每个长度的概率，我们需要不断从子树中选过来
      - 如果以任意顺序合并，维护概率需要直到重链长度之和，但是我们又需要记录每个重链长度的概率，肯定不行。
      - 那么我们就先枚举重链长度 u，然后需要计算其他子树重链之和为 k 的概率。
        - 每次枚举都要两边卷起来，复杂度 n^3
    - B 性质说树高不超过 100，正解和高度有关？说明另一个维度记录重链长度，那么我们如何计算概率？
    - 考虑概率变成方案数！因为我们直到所有长度的概率总和是 1，所以计算每个长度的方案数。
    - 正比就是选择麻。
      - f[v][i] 表示已经选择了某条长度为 i 的概率
      - 我们酸
  - 09:59 不慌
    - 整理一下概率空间，计算 u 的时候假设所有 v 的每个长度的重链的概率 f[v][j] 已经计算好。
      - 首先 u 以对应概率确定所有 v 的重链长度，然后 u 以正比于重链长度的概率选择重链，得到一个重链为 i 的方案。
      - 我们 f 如果是方案数量是不影响比例的，假设我们 f 就是比例。
      - 则
    - 设 f[u][i] 表示已经确定一个长度为 i 的重链，所有其他重链的方案数。
    - 设 g[u][i] 表示重链总和为 i 的方案数（某种可选点总空间）
  - 10:08
    - 发现方案数还是要记录综合，我们要固定一个 "数量"
    - 那么 g 的计算是否可逆？
- 10:11 现在快 2h 了，情况是 T1 还是不会阿。
  - 暴力是什么：f[u][i][j] 表示节点 u 选择了一个长度为 i 的重链，其他重链长度总和为 j 的概率。
    - 用长链剖分优化这个？
- 10:15 我们换个脑子，先快速去那后面的暴力分数，然后回来继续思考 T1
  - ok 所以 T1 不好作是因为我一直在用结构强行维护题目描述的概率过程，考虑转化，如何
    - 考虑继续题目的随即过错
    - 假设 f 只保证比例正确，则此时数量上是平均的，f[u][i] 表示选择某个长度为 i 的重链的局面的选法数量之和，g[u][i] 表示选择某个长度为 i 的重链的局面的数量。
    - 这里就是问题，我们想要求的是倒数之和，而这个无法维护。
  - 10:46 那么只能转化概率过程了。
- 算了，快速写暴力吧
- 11:00 比赛过半，现在 0pts 心态炸了，后面两个题完全没有思路阿啊啊啊啊啊啊啊啊
- 11:10 写了 T2 15pts
- 11:20 写了 T3 8pts
- 直接考虑 T1
  - 考虑启发式合并
  - 转成计数问题，从下往上决定重子节点，每个节点会等概率的选择子节点重链上的某一个点标记。
  - 这样 f[u][j] 表示已经\
  - 现在难点是：每一步骤都要处以分母，而分母维护需要占用一个维度。
  - 那么就是跳过这一部，本质上最重要的就是对每个节点计算它是重边的概率。
  - 每次字数合并
  - 我们 DP f[u][i] 表示整个字数，重边总和为 j 的方案数，然后每个字数暴力撤销然后计算。
  - 本来是一个卷积，怎么快速
  - 可以确认的是，如果能算每个点每个长度的概率，就可以计算答案。
    - 怎么高啊啊啊。
- 12:02 直接分治复杂度不太对，但是也有道理
  - 我们重自节点暴力处理是对的，
  - 然后对所有轻自节点分治。
    - 就是我们先合并所有轻自节点，最后暴力和重儿子合并。
- 12:33 写了 T1 的 n^2\log n，5000 不知道会跑多久，希望能卡过去。
- 还有一个小时，T1 不会优化，那么我们只能去拼 T3 的分了。
  - 考虑 m=2，则我们枚举第一个数的区间，判断是否可以缩减
- 13:12 写了 T3 24pts 暴力
  - 现在预期是 [64,100]+25+24=[113,149]
*/