#include <bits/stdc++.h>
using namespace std;
using ll = long long;
constexpr int mod = 998244353;
int main() {
   ifstream cin("recollector.in");
   ofstream cout("recollector.out");
   ios::sync_with_stdio(false);
   cin.tie(nullptr);
   int c, t;
   cin >> c >> t;
   while (t--) {
      int n;
      cin >> n;
      vector<vector<int>> e(n + 1);
      for (int i = 1, u, v; i < n; i++) cin >> u >> v, e[u].emplace_back(v), e[v].emplace_back(u);
      auto qpow = [&](int a, int b) {
         int res = 1;
         while (b) b & 1 && (res = 1ll * res * a % mod), a = 1ll * a * a % mod, b >>= 1;
         return res;
      };
      vector<int> fa(n + 1), siz(n + 1, 1), q;
      function<void(int, int)> dfs = [&](int u, int p) {
         fa[u] = p;
         for (auto v : e[u]) {
            if (v == p) continue;
            dfs(v, u), siz[u] += siz[v];
         }
         q.emplace_back(u);
      };
      dfs(1, 0);
      vector<int> son(n + 1);
      int ans = 0;
      function<void(int)> solve = [&](int k) {
         if (k > n) {
            vector<int> l(n + 1);
            for (auto i : q) l[i] = l[son[i]] + 1;
            int res = 0;
            for (int i = 1; i <= n; i++)
               if (fa[i] && son[fa[i]] ^ i)
                  res = (res + siz[i]) % mod;
            for (int i = 1; i <= n; i++) {
               if (!son[i]) continue;
               int sum = 0;
               for (auto j : e[i]) {
                  if (j == fa[i]) continue;
                  sum = (sum + l[j]) % mod;
               }
               res = 1ll * res * l[son[i]] % mod * qpow(sum, mod - 2) % mod;
            }
            return ans = (ans + res) % mod, void();
         }
         if (fa[k] && e[k].size() == 1) solve(k + 1);
         else {
            for (auto u : e[k]) {
               if (u == fa[k]) continue;
               son[k] = u, solve(k + 1);
            }
         }
      };
      solve(1), cout << ans << "\n";
   }
   return 0;
}