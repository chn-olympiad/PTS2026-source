#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

#define cfor(i, a, b) for (int i = a; i <= b; i++)
#define ofor(i, a, b) for (int i = a; i < b; i++)
#define bfor(i, a, b) for (int i = a; i >= b; i--)
#define mset(a, x) memset(a, x, sizeof(a))
#define lowbit(x) (x & (-x))
const int X = 1e5 + 5;
const int inf = 0x3f3f3f3f;

int C, n, Q;
vector<int> to1[X], to2[X];

void spec_1() {
  int cen = 0;
  cfor (i, 1, n) if (to1[i].size() == n - 1) cen = i;

  cin >> Q;
  while (Q--) {
    int s, t, ox, oy, r;
    cin >> s >> t >> ox >> oy >> r;
    vector<int> S, T;
    if (ox == 0) S.push_back(s);
    else {
      S.push_back(s);
      if (t != s) S.push_back(t);
      if (s != cen and t != cen and s != t) S.push_back(cen);
    }

    if (oy == 0) T.push_back(t);
    else {
      T.push_back(t);
      if (s != t) T.push_back(s);
      if (s != cen and t != cen and s != t) T.push_back(cen);
    }

    int ans = 0;
    for (int x: S) {
      for (int y: T) {
        int d = 0;
        if (x == cen) {
          if (y == cen) d = 1;
          else d = 2;
        }
        else {
          if (y == x) d = 1;
          else if (y == cen) d = 2;
          else d = 3;
        }
        ans += (d <= r);
      }
    }
    cout << ans << "\n";
  }
  return;
}

int fa[X][20], dep[X];
void dfs_spec_2(int u) {
  for (int v: to1[u]) {
    if (v == fa[u][0]) continue;
    fa[v][0] = u;
    dep[v] = dep[u] + 1;
    cfor (i, 1, __lg(n))
      fa[v][i] = fa[fa[v][i - 1]][i - 1];
    dfs_spec_2(v);
  }
  return;
}

int LCA(int u, int v) {
  if (dep[u] < dep[v]) swap(u, v);
  bfor (i, __lg(n), 0)
    if (dep[fa[u][i]] >= dep[v])
      u = fa[u][i];
  if (u == v) return u;
  bfor (i, __lg(n), 0)
    if (fa[u][i] != fa[v][i])
      u = fa[u][i], v = fa[v][i];
  return fa[u][0];
}

void spec_2() {
  dep[1] = 1;
  dfs_spec_2(1);
  cin >> Q;
  while (Q--) {
    int s, t, ox, oy, r;
    cin >> s >> t >> ox >> oy >> r;
    if (ox == 0 and oy == 0)
      cout << (s == t) << "\n";
    else if (ox == 0 or oy == 0)
      cout << "1\n";
    else {
      cout << dep[s] + dep[t] - 2 * dep[LCA(s, t)] + 1 << "\n";
    }
  }
  return;
}

int main() {
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
  ios::sync_with_stdio(false); cin.tie(nullptr);
  cin >> C >> n;
  ofor (i, 1, n) {
    int u, v;
    cin >> u >> v;
    to1[u].push_back(v);
    to1[v].push_back(u);
  }
  if (C == 1) spec_1();
  else if (C == 2) spec_2();
  return 0;
}