#include <bits/stdc++.h>
using namespace std;

constexpr int N = 1e5 + 5;

int sub_id, n, m, root;

vector<int> G[N];

int main() {
  assert(freopen("industry.in", "r", stdin));
  assert(freopen("industry.out", "w", stdout));
  cin.tie(nullptr)->sync_with_stdio(false);
  cin >> sub_id >> n;

  sub_id = 1;

  for (int i = 1; i < n; ++i) {
    int u, v;
    cin >> u >> v;
    G[u].push_back(v);
    G[v].push_back(u);
  }

  for (int i = 1; i <= n; ++i) {
    if (static_cast<int>(G[i].size()) == n - 1) {
      root = i;
    }
  }

  cin >> m;
  while (m--) {
    int s, t, ox, oy, r;
    cin >> s >> t >> ox >> oy >> r;

    if (sub_id == 1) {
      int ans = 0;
      int dis = (s == t ? 1 : ((s == root || t == root) ? 2 : 3));
      if (s == t) {
        ans = 1;
      } else if (ox == 0 && oy == 0) {
        if (r == 1) {
          ans = (s == t);
        } else if (r == 2) {
          if (s == t || s == root || t == root) {
            ans = 1;
          } else {
            ans = 0;
          }
        } else {
          ans = 1;
        }
      } else if (ox == 1 && oy == 0) {
        if (r == 1) {
          ans = 1;
        } else if (r == 2) {
          ans = 2;
        } else {
          ans = dis;
        }
      } else if (ox == 0 && oy == 1) {
        if (r == 1) {
          ans = 1;
        } else if (r == 2) {
          ans = 2;
        } else {
          ans = dis;
        }
      } else {
        if (r == 1) {
          ans = dis;
        } else if (r == 2) {
          if (s == root || t == root) {
            ans = dis * dis;
          } else {
            ans = 7;
          }
        } else {
          ans = dis * dis;
        }
      }
      cout << ans << '\n';
    }
  }
  return 0;
}