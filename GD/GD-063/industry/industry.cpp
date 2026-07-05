#include <bits/stdc++.h>
using namespace std;

namespace sub1 {
int n;
constexpr int N = 2005;
vector<int> g[N];
int m;
int dep[N], mdep[N], rnk[N][N];
multiset<int, greater<int>> s[N];
auto cmp = [](int x, int y) { return s[x] > s[y]; };
multiset<int, decltype(cmp)> o(cmp);
vector<int> a[N];
void dfs1(int x, int fa) {
  mdep[x] = dep[x];
  for (auto v : g[x])
    if (v != fa) {
      dep[v] = dep[x] + 1;
      dfs1(v, x);
      mdep[x] = max(mdep[x], mdep[v]);
    }
  a[mdep[x] - dep[x]].push_back(x);
}
void getrnk(int rt) {
  for (int i = 0; i <= n; i++) s[i].clear(), a[i].clear();
  dfs1(rt, 0);
  int R = n;
  for (int i = 0; i <= n; i++) {
    for (auto u : a[i]) {
      for (auto v : g[u])
        if (dep[v] > dep[u]) s[u].insert(-rnk[rt][v]);
    }
    o.clear();
    for (auto u : a[i]) o.insert(u);
    vector<int> now;
    for (auto x : o) now.push_back(x);
    reverse(now.begin(), now.end());
    for (int l = 0, r = 0; l < now.size(); l = r) {
      while (r < now.size() && s[now[r]] == s[now[l]]) ++r;
      R -= r - l;
      for (int j = l; j < r; j++) rnk[rt][now[j]] = R + 1;
    }
  }
  // cerr << rt << " : ";
  // for (int i = 1; i <= n; i++) cerr << rnk[rt][i] << ' ';
  // cerr << endl;
}
void solve() {
  cin >> n;
  for (int i = 1; i < n; i++) {
    int u, v;
    cin >> u >> v;
    g[u].push_back(v), g[v].push_back(u);
  }
  for (int i = 1; i <= n; i++) getrnk(i);
  cin >> m;
  while (m--) {
    int s, t, ox, oy, r;
    cin >> s >> t >> ox >> oy >> r;
    cout << (rnk[s][t] <= r ? 1 : 0) << '\n';
  }
}
}  // namespace sub1
int main() {
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);

  ios::sync_with_stdio(false);
  cin.tie(0);
  int c;
  cin >> c;
  c = 5;
  if (5 <= c && c <= 8) {
    sub1::solve();
  }

  return 0;
}