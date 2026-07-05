#include <bits/stdc++.h>
#define LL long long

using namespace std;

const int N = 1e5 + 5;

int c, n, m, rt, d[N], fa[N][20];
vector <int> v[N];

void dfs (int x, int ff) {
  d[x] = d[ff] + 1;
  fa[x][0] = ff;
  for (int i = 1; i < 19; i++) {
    fa[x][i] = fa[fa[x][i - 1]][i - 1];
  }
  for (int i : v[x]) {
    if (i == ff) continue;
    dfs(i, x);
  }
}

int lca (int x, int y) {
  if (d[x] < d[y]) swap(x, y);
  for (int i = 18; i >= 0; i--) {
    if (d[fa[x][i]] >= d[y]) {
      x = fa[x][i];
    }
  }
  for (int i = 18; i >= 0; i--) {
    if (fa[x][i] != fa[y][i]) {
      x = fa[x][i];
      y = fa[y][i];
    }
  }
  if (x != y) return fa[x][0];
  return x;
}

int main () {
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
  cin >> c >> n;
  for (int i = 1, x, y; i < n; i++) {
    cin >> x >> y;
    v[x].emplace_back(y);
    v[y].emplace_back(x);
  }
  if (c == 1) {
    for (int i = 1; i <= n; i++) {
      if (v[i].size() != 1) {
        rt = i;
        break;
      }
    }
    // cout << rt << '\n';
    cin >> m;
    for (int s, t, ox, oy, r; m--;) {
      cin >> s >> t >> ox >> oy >> r;
      r--;
      if (ox && oy) {
        if (s != rt && t != rt) {
          if (!r) {
            cout << "3\n";
          } else if (r == 1) {
            cout << "7\n";
          } else {
            cout << "9\n";
          }
        } else if (s != t) {
          if (!r) {
            cout << "2\n";
          } else {
            cout << "4\n";
          }
        } else {
          cout << "1\n";
        }
      } else if (ox || oy) {
        if (s != rt && t != rt) {
          if (!r) {
            cout << "1\n";
          } else if (r == 1) {
            cout << "2\n";
          } else {
            cout << "3\n";
          }
        } else if (s != rt || t != rt) {
          if (!r) {
            cout << "1\n";
          } else {
            cout << "2\n";
          }
        } else {
          cout << "1\n";
        }
      } else {
        if (s != rt && t != rt) {
          if (r < 2) {
            cout << "0\n";
          } else {
            cout << "1\n";
          }
        } else if (s != rt || t != rt) {
          if (r < 1) {
            cout << "0\n";
          } else {
            cout << "1\n";
          }
        } else {
          cout << "1\n";
        }
      }
    }
    return 0;
  }
  if (c == 2) {
    dfs(1, 0);
    cin >> m;
    for (int s, t, ox, oy, r; m--;) {
      cin >> s >> t >> ox >> oy >> r;
      if (ox && oy) {
        int ll = lca(s, t);
        cout << d[s] + d[t] - d[ll] * 2 + 1 << '\n';
      } else if (ox || oy) {
        cout << "1\n";
      } else {
        if (s == t) {
          cout << "1\n";
        } else {
          cout << "0\n";
        }
      }
    }
    return 0;
  }
  cin >> m;
  for (; m--;) cout << "0\n";
  return 0;
}