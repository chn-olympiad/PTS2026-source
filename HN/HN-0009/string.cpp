#include <bits/stdc++.h>
#define ALL(v) begin(v), end(v)
#define PAR(v, l, r) v.data() + l, v.data() + r

using u32 = uint32_t;
using i64 = int64_t;
using u64 = uint64_t;

int n, k;
std::string s, rs;

int sp;
std::vector<int> val, fail;
std::vector<std::array<int, 2>> to;
void New() { to.push_back({-1, -1}), val.push_back(-2), fail.push_back(0); }
void Reset() { to.clear(), val.clear(), fail.clear(); }
void Push(const std::string &s, int v, bool c = false) {
  int u = 0;
  for (char c : s) {
    if (to[u][c ^ 48] < 0) to[u][c ^ 48] = to.size(), New();
    u = to[u][c ^ 48];
  }
  val[u] = v;
  if (c) sp = u;
}
void Ac() {
  std::queue<int> q;
  auto upd = [&](int u) {
    if (val[u] < -1) val[u] = val[fail[u]];
    q.push(u);
  };
  for (int v : to[0])
    if (~v) upd(v);
  for (int u; q.size();) {
    u = q.front(), q.pop();
    for (int i : {0, 1})
      if (~to[u][i])
        fail[to[u][i]] = to[fail[u]][i], upd(to[u][i]);
      else
        to[u][i] = to[fail[u]][i];
  }
}
void Make() {
  rs = s, std::reverse(ALL(rs)), Reset(), New();
  for (int i = 0; i < rs.size(); ++i) {
    int val = rs.size() - i - 1;
    if (rs[i] == '1') val = -1;
    Push(char(rs[i] ^ 1) + rs.substr(i + 1), val);
  }
  for (int i = 1; i < rs.size(); ++i) Push(rs.substr(i), rs.size() - i);
  Push(rs, rs.size() - 1, true), Ac();
}

void Proc() {
  std::cin >> n >> k >> s;
  Make();

  if (s == "0" && k) return void(std::cout << "Impossible\n");
  int cur = 0, sum = 0;
  for (int i = n - 1; ~i; --i) {
    cur = to[cur][s[i] ^ 48];
    sum += ~val[cur] ? val[cur] : n - i;
  }
  if (sum > k) return void(std::cout << "Impossible\n");

  if (k <= 2000) {
    std::vector<std::array<std::vector<std::bitset<2005>>, 2>> dp(1);
    for (int o : {0, 1}) dp[0][o].resize(to.size());
    dp[0][0][0][0] = true;

    auto construct = [&](auto self, int ans, int a, int b, int c) {
      if (!ans) return assert(!a && !b && !c), void(std::cout << '\n');
      c -= ~val[b] ? val[b] : ans;
      for (int x = 0; x < to.size(); ++x)
        for (int o : {0, 1})
          if (to[x][o] == b) {
            if (dp[ans - 1][a][x][c])
              return std::cout << o, self(self, ans - 1, a, x, c);
            if (b == sp && dp[ans - 1][0][x][c])
              return std::cout << o, self(self, ans - 1, 0, x, c);
          }
      assert(false);
    };

    int lim = std::max<int>(250, 1E6 / to.size());
    for (int ans = 0; ans <= lim; ++ans) {
      dp.push_back(dp[0]), dp.back()[0][0][0] = false;
      for (int a : {0, 1})
        for (int b = 0; b < to.size(); ++b) {
          if (dp[ans][a][b].none()) continue;
          if (a && dp[ans][a][b][k]) return construct(construct, ans, a, b, k);
          for (int o : {0, 1}) {
            int d = to[b][o], w = ~val[d] ? val[d] : ans + 1;
            dp[ans + 1][a | (d == sp)][d] |= dp[ans][a][b] << w;
          }
        }
    }
    std::cout << "Impossible\n";
  } else {
    std::vector<std::array<std::vector<std::bitset<3005>>, 2>> dp(1);
    for (int o : {0, 1}) dp[0][o].resize(to.size());
    dp[0][0][0][0] = true;

    auto construct = [&](auto self, int ans, int a, int b, int c) {
      if (!ans) return assert(!a && !b && !c), void(std::cout << '\n');
      c -= ~val[b] ? val[b] : ans;
      for (int x = 0; x < to.size(); ++x)
        for (int o : {0, 1})
          if (to[x][o] == b) {
            if (dp[ans - 1][a][x][c])
              return std::cout << o, self(self, ans - 1, a, x, c);
            if (b == sp && dp[ans - 1][0][x][c])
              return std::cout << o, self(self, ans - 1, 0, x, c);
          }
      assert(false);
    };

    int lim = std::max<int>(300, 1E6 / to.size());
    for (int ans = 0; ans <= lim; ++ans) {
      dp.push_back(dp[0]), dp.back()[0][0][0] = false;
      for (int a : {0, 1})
        for (int b = 0; b < to.size(); ++b) {
          if (dp[ans][a][b].none()) continue;
          if (a && dp[ans][a][b][k]) return construct(construct, ans, a, b, k);
          for (int o : {0, 1}) {
            int d = to[b][o], w = ~val[d] ? val[d] : ans + 1;
            dp[ans + 1][a | (d == sp)][d] |= dp[ans][a][b] << w;
          }
        }
    }
    std::cout << "Impossible\n";
  }
}

int main() {
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int c, t;
  std::cin >> c >> t;
  while (t--) Proc();

  return 0;
}