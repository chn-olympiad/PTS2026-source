#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5;
int T, n, m, k, c[N], f[N][25], h[N];
vector<int> e[N];
int C(int x, int y) {
  if (x != k && y != k) return (x != y ? 2 : 0);
  if (x != k && y == k) return 1;
  if (x == k && y != k) return 1;
  if (x == k && y == k) return 0;
}
void S(int u, int fa) {
  h[u] = h[fa] + 1, f[u][0] = fa;
  for (int i = 1; (1 << i) <= h[u]; i++) f[u][i] = f[f[u][i - 1]][i - 1];
  for (int v : e[u]) {
    v != fa && (S(v, u), 1);
  }
}
int L(int x, int y) {
  h[x] > h[y] && (swap(x, y), 1);
  for (int i = 20; ~i; i--) {
    h[f[y][i]] >= h[x] && (y = f[y][i]); 
  }
  if (x == y) return x;
  for (int i = 20; ~i; i--) {
    f[x][i] != f[y][i] && (x = f[x][i], y = f[y][i]);
  }
  return f[x][0];
}
int main() {
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
  cin.tie(0)->sync_with_stdio(0);
  cin >> T >> n;
  for (int i = 1, u, v; i < n; i++) {
    cin >> u >> v;
    c[u]++, c[v]++, e[u].push_back(v), e[v].push_back(u);
  }
  k = max_element(c + 1, c + n + 1) - c, S(1, 0);
  cin >> m;
  for (int s, t, o1, o2, r; m; m--) {
    cin >> s >> t >> o1 >> o2 >> r;
    if (T == 1) {
      set<int> a, b;
      a.insert(s), b.insert(t);
      o1 && (a.insert(k), a.insert(t), 1);
      o2 && (b.insert(k), b.insert(s), 1);
      int c = 0;
      for (int x : a) for (int y : b) c += C(x, y) < r;
      cout << c << "\n";
    } else {
      cout << (o1 && o2 ? h[s] + h[t] - 2 * h[L(s, t)] + 1 : o1 + o2) << "\n";
    }
  }
  return 0;
}
// 祝祝祝祝祝祝祝祝祝祝祝祝祝祝