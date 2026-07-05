#include <bits/stdc++.h>
using namespace std;
using tp = int;
using ll = long long int;
constexpr ll INF = 1e18;
#define FULL(v) begin(v), end(v)
#define ALL(v, l, r) begin(v) + l, begin(v) + r + 1

template <typename T>
bool ckmax(T &x, T y) {
   if (y > x) return x = y, 1;
   return 0;
}
template <typename T>
bool ckmin(T &x, T y) {
   if (y < x) return x = y, 1;
   return 0;
}

constexpr tp mod = 998244353;
tp norm(tp x) { return x + (x < 0) * mod - (x >= mod) * mod; }
void add(tp &x, tp y) { x = norm(x + y); }
tp pow(tp x, tp y) {
   tp z = 1;
   for (; y; x = 1ll * x * x % mod, y >>= 1)
      if (y & 1) z = 1ll * z * x % mod;
   return z;
}

constexpr tp N = 1e5 + 5;
tp n, q, rt;
array<tp, N> cnt, dep;
array<vector<tp>, N> e;
array<array<tp, 17>, N> fa;

void dfs(tp u, tp ff) {
   fa[u][0] = ff;
   for (tp i = 1; i < 17; ++i) fa[u][i] = fa[fa[u][i - 1]][i - 1];
   for (auto v : e[u])
      if (v != ff) dep[v] = dep[u] + 1, dfs(v, u);
   return ;
}
tp lca(tp x, tp y) {
   if (dep[x] < dep[y]) swap(x, y);
   for (tp i = 16; ~i; --i)
      if (dep[fa[x][i]] >= dep[y]) x = fa[x][i];
   if (x == y) return x;
   for (tp i = 16; ~i; --i)
      if (fa[x][i] != fa[y][i]) x = fa[x][i], y = fa[y][i];
   return fa[x][0];
}
tp dis(tp x, tp y) {
   return dep[x] + dep[y] - 2 * dep[lca(x, y)] + 1;
}

tp f(tp x, tp y) {
   if (x == y) return 1;
   if (x == rt || y == rt) return 2;
   return 3;
}

tp WORK(tp c) {
   cin >> n;
   for (tp i = 1, u, v; i < n; ++i)
      cin >> u >> v, cnt[u]++, cnt[v]++, e[u].emplace_back(v), e[v].emplace_back(u);
   cin >> q;
   if (c == 1) {
      for (tp i = 1; i <= n; ++i)
         if (cnt[i] == n - 1) rt = i;
      for (tp i = 1, s, t, ox, oy, r; i <= q; ++i) {
         cin >> s >> t >> ox >> oy >> r;
         vector<tp> vx{s}, vy{t};
         if (ox == 1) {
            if (t != s) vx.emplace_back(t);
            if (s != rt && t != rt) vx.emplace_back(rt);
         }
         if (oy == 1) {
            if (t != s) vy.emplace_back(s);
            if (s != rt && t != rt) vy.emplace_back(rt);
         }
         tp ret = 0;
         for (auto x : vx)
            for (auto y : vy) ret += f(x, y) <= r;
         cout << ret << "\n";
      }
      return 0;
   }
   else {
      dfs(1, 0);
      for (tp i = 1, s, t, ox, oy, r; i <= q; ++i) {
         cin >> s >> t >> ox >> oy >> r;
         if (ox + oy == 2) cout << dis(s, t) << "\n";
         else if (ox + oy == 1) cout << "1\n";
         else cout << (s == t) << "\n";
      }
      return 0;
   }
   return 0;
}

int main() {
   freopen("industry.in", "r", stdin), freopen("industry.out", "w", stdout);
   ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
   tp c, t = 1; cin >> c;
   while (t--) WORK(c);
   return 0;
}