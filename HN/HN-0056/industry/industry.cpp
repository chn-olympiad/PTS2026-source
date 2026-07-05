#include <iostream>
#include <vector>
#include <algorithm>
#include <ctime>
using namespace std;
const int maxn = 100010;
int C, n;
vector <int> e[maxn], a[2010][2010], p[maxn];
int rt;
int f[2010][2010], d[2010][2010];
int c (int x, int y) {
  if (!a[rt][x].size ()) {
    return (a[rt][y].size () ? -1 : 0);
  }
  if (!a[rt][y].size ()) {
    return (a[rt][x].size () ? 1 : 0);
  }

  if (d[rt][x] > d[rt][y]) return 1;
  if (d[rt][x] < d[rt][y]) return -1;
  for (int i = 0; i < min (a[rt][x].size (), a[rt][y].size ()); i++) {
    int v = c (a[rt][x][i], a[rt][y][i]);
    if (v != 0) return v;
  }
  if (a[rt][x].size () > a[rt][y].size ()) return 1;
  if (a[rt][x].size () == a[rt][y].size ()) return 0;
  return -1;
}
bool cmp (int x, int y) {
  return c (x, y) == 1;
}   
void dfs (int x, int fa) {
  for (int y : e[x]) {
    if (y == fa) continue;
    dfs (y, x);
    d[rt][x] = max (d[rt][x], d[rt][y]);
  }
  a[rt][x] = e[x];
  if (x != rt)
  for (auto i = a[rt][x].begin ();; i++) {
    if (*i == fa) {a[rt][x].erase (i); break;}
  }

  d[rt][x] ++;
  sort (a[rt][x].begin (), a[rt][x].end (), cmp);
}
int main () {
  freopen ("industry.in", "r", stdin);
  freopen ("industry.out", "w", stdout);
  cin.tie (0)->sync_with_stdio (false);
  cin >> C >> n;
  for (int i = 1; i < n; i++) {
    int u, v; cin >> u >> v;
    e[u].push_back (v);
    e[v].push_back (u);
  }

    for (rt = 1; rt <= n; rt++) {
      dfs (rt, 0);
      for (int i = 1; i <= n; i++) {
        p[rt].push_back (i);
      }
      sort (p[rt].begin (), p[rt].end (), cmp);
      int cnt = 0;
      for (int i = 0; i < n; i++) {
        if (i == 0 || c (p[rt][i - 1], p[rt][i]) == 1) cnt = i + 1;
        f[rt][p[rt][i]] = cnt;
      }
    }
  int m; cin >> m;
  for (int i = 1; i <= m; i++) {
    int x, y, ox, oy, r;
    cin >> x >> y >> ox >> oy >> r;
    cout << (f[x][y] <= r) << '\n';
  }
  // cerr << clock ();
  return 0;
}

/*
g++ industry.cpp -o industry -std=gnu++14 -O2 -static && ./industry
*/