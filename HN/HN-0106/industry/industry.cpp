// 39 X 03

#include <bits/stdc++.h>

using namespace std;

const int N = 2e3 + 5;

int c, n, m, f[N][N];
string S[N][N];

vector<int> g[N], G[N][N];

void s (int x, int fa, int rt) {
  if (g[x].size () == 1 && x ^ rt) {
    S[rt][x] = 'z', G[rt][x].push_back (x);
  } else {
    G[rt][x].push_back (x);
    for (auto to : g[x]) {
      if (to ^ fa) {
        s (to, x, rt);
        for (auto y : G[rt][to]) {
          G[rt][x].push_back (y), S[rt][x] += S[rt][y];
        }
      }
    }
  }
  S[rt][x] = '(' + S[rt][x] + ')';
//  cout << rt << " " << x << " " << S[rt][x] << '\n';
}

bool cmp (string &i, string &j) {
  int p = 0;
  for (; p < min (i.size (), j.size ()); ++p) {
    if (i[p] != j[p]) {
      break;
    }
  }
  return (p >= min (i.size (), j.size ()) ? i.size () > j.size () : i[p] > j[p]);
}

int main () {
  freopen ("industry.in", "r", stdin);
  freopen ("industry.out", "w", stdout);
  ios :: sync_with_stdio (0), cin.tie (0);
  cin >> c >> n;
  for (int i = 1, x, y; i < n; ++i) {
    cin >> x >> y;
    g[x].push_back (y), g[y].push_back (x);
  }
  cin >> m;
  for (int i = 1; i <= n; ++i) {
    s (i, 0, i);
  }
  for (int s, t, ox, oy, r; m--; ) {
    cin >> s >> t >> ox >> oy >> r;
    if (f[s][t]) cout << (f[s][t] <= r) << '\n';
    else {
      f[s][t] = 1;
      vector<string> vtmp;
      for (auto i : G[s][t]) {
        if (i ^ t) {
          vtmp.push_back (S[s][i]);
        }
      }
      sort (vtmp.begin (), vtmp.end (), cmp);
      for (int i = 1; i <= n; ++i) {
        vector<string> v1;
        for (auto j : G[s][i]) {
          if (j ^ i) {
            v1.push_back (S[s][j]);
          }
        }
        sort (v1.begin (), v1.end (), cmp);
        int res;
        for (res = 0; res < min (v1.size (), vtmp.size ()); ++res) {
          if (cmp (v1[res], vtmp[res]) || cmp (vtmp[res], v1[res])) break;
        }
        f[s][t] += (res >= min (v1.size (), vtmp.size ()) ? v1.size () > vtmp.size () : cmp (v1[res], vtmp[res]));
      }
      cout << (f[s][t] <= r) << '\n';
    }
  }
  return 0;
}
