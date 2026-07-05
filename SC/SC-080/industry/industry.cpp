#include <bits/stdc++.h>
using namespace std;

const int N = 1e5;
int n, m;
vector<int> e[N + 1];
int fa[N + 1], dep[N + 1], siz[N + 1];

void dfs(int x, int fax) {
  fa[x] = fax;
  dep[x] = dep[fax] + 1;
  siz[x] = 1;
  for (int y : e[x]) {
    if (y != fax) {
      dfs(y, x);
      siz[x] += siz[y];
    }
  }
  return;
}

int cal_lca(int x, int y) {
  if (dep[x] < dep[y]) {
    swap(x, y);
  }
  while (dep[x] > dep[y]) {
    x = fa[x];
  }
  while (x != y) {
    x = fa[x];
    y = fa[y];
  }
  return x;
}

int cal_dis(int x, int y) {
  return dep[x] + dep[y] - 2 * dep[cal_lca(x, y)] + 1;
}

int main() {
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
  ios::sync_with_stdio(0);
  cin.tie(0);
  int _c;
  cin >> _c >> n;
  for (int i = 1; i < n; i++) {
    int x, y;
    cin >> x >> y;
    e[x].push_back(y);
    e[y].push_back(x);
  }
  cin >> m;
  if (_c == 1) {
    int x = 0;
    for (int i = 1; i <= n; i++) {
      if (e[i].size() > 1) {
        x = i;
        break;
      }
    }
    while (m--) {
      int s, t, ox, oy, r;
      cin >> s >> t >> ox >> oy >> r;
      if (s == t) {
        cout << 1;
      }
      else {
        if (s == x || t == x) {
          if (!ox && !oy) {
            cout << (r >= 2);
          }
          else {
            cout << (r == 1 ? 1 : 2) * (ox + oy);
          }
        }
        else {
          if (!ox && !oy) {
            cout << (r >= 3);
          }
          else if (ox && oy) {
            cout << (r == 1 ? 3 : (r == 2 ? 7 : 9));
          }
          else {
            cout << (r == 1 ? 1 : (r == 2 ? 2 : 3));
          }
        }
      }
      cout << "\n";
    }
    return 0;
  }
  dfs(1, 0);
  if (_c == 2) {
    while (m--) {
      int s, t, ox, oy, r;
      cin >> s >> t >> ox >> oy >> r;
      if (!ox && !oy){
        cout << (s == t);
      }
      else if (ox && oy) {
        cout << cal_dis(s, t);
      }
      else {
        cout << 1;
      }
      cout << "\n";
    }
  }
  return 0;
}