#include <bits/stdc++.h>
#define int long long

using namespace std;

const int N = 1005;

int a[N], b[N];
bool iscon[N][N];
int deq[N], de2[N];
int na[N], prea[N];
int dp[N][N], vis[N][N];
vector<int> g[N][N], rg[N][N];
vector<int> path, ans;
vector<vector<int>> paths;
int n, m, oh;
bool ok;

void dfs(int u, int v) {
  path.push_back(v);
  if (u == m) {
    if (v == n) {
      paths.push_back(path);
    }
    path.pop_back();
    return;
  }
  for (int x : g[u][v]) {
    dfs(u + 1, x);
  }
  path.pop_back();
}

void dfs2(int h, int t) {
  oh++;
  if (oh >= 80000) {
    return;
  }
  // cout << h << ' ' << t << "&&\n";
  // for (int i : ans) {
  //   cout << i << ' ';
  // }
  // cout << "&&\n";
  if (ok) {
    return;
  }
  if (t - h < m) {
    h = n + 1, t = 2 * n;
    for (int i = n + 1; i <= 2 * n; i++) {
      de2[i] = a[i - n];
    }
    for (int i : ans) {
      if (i == 1) {
        de2[++t] = de2[h] ^ de2[h + 1];
        h += 2;
      } else {
        de2[--h] = de2[t] ^ de2[t - 1];
        t -= 2;
      }
      // cout << i << ' ';
    }
    for (int i = h; i <= t; i++) {
      // cout << de2[i] << ':';
      if (b[i - h + 1] != de2[i]) {
        return;
        // cout << '\n';
      }
    }
    ok = 1;
    cout << "Yes\n";
    for (int i : ans) {
      cout << i << ' ';
    }
    cout << '\n';
    return;
  }
  // cout << deq[h] << ' ' << deq[h + 1] << ' ' << deq[t] << ' ' << deq[t - 1] << "AH?\n";
  if (iscon[deq[h]][deq[h + 1]]) {
    ans.push_back(1);
    int a = deq[h], b = deq[h + 1], c = deq[t + 1];
    deq[t + 1] = deq[h];
    dfs2(h + 2, t + 1);
    ans.pop_back();
    deq[h] = a, deq[h + 1] = b, deq[t + 1] = c;
  }
  if (iscon[deq[t]][deq[t - 1]]) {
    ans.push_back(2);
    int a = deq[h - 1], b = deq[t - 1], c = deq[t];
    deq[h - 1] = deq[t];
    dfs2(h - 1, t - 2);
    ans.pop_back();
    deq[h - 1] = a, deq[t - 1] = b, deq[h + 1] = c;
  }
}

void solve() {
  cin >> n >> m;
  for (int i = 1; i <= n; i++) {
    cin >> a[i];
  }
  for (int i = 1; i <= m; i++) {
    cin >> b[i];
  }
  for (int posa = 0; posa < n; posa++) {
    paths.clear();
    for (int i = 0; i <= m; i++) {
      for (int j = 0; j <= n; j++) {
        dp[i][j] = 0, rg[i][j].clear();
        g[i][j].clear(), rg[i][j].clear();
      }
    }
    dp[0][0] = 1;
    for (int i = 1; i <= n; i++) {
      na[i] = a[(i + posa - 1) % n + 1];
      prea[i] = prea[i - 1] ^ na[i];
      // cout << na[i] << ' ';
    }
    // cout << "!!-\n";
    for (int i = 1; i <= m; i++) {
      for (int l = 1; l <= n; l++) {
        if (dp[i - 1][l - 1]) {
          for (int r = l; r <= n; r++) {
            if ((prea[r] ^ prea[l - 1]) == b[i]) {
              dp[i][r] = 1;
              g[i - 1][l - 1].push_back(r);
              rg[i][r].push_back(l - 1);
            }
          }
        }
      }
    }
    dfs(0, 0);
    for (auto path : paths) {
      for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
          iscon[i][j] = 0;
        }
      }
      // for (int i : path) {
      //   cout << i << ' ';
      // }
      // cout << "?\n";
      for (int i = 0; i + 1 < path.size(); i++) {
        for (int x = path[i] + 1; x <= path[i + 1]; x++) {
          for (int y = path[i] + 1; y <= path[i + 1]; y++) {
            iscon[(x + posa + n - 1) % n + 1][(y + posa + n - 1) % n + 1] = 1;
          }
        }
      }
      for (int i = n + 1; i <= 2 * n; i++) {
        deq[i] = i - n;
      }
      ok = 0;
      oh = 0;
      dfs2(n + 1, 2 * n);
      if (ok) {
        return;
      }
    }
  }
  cout << "No\n";
}

signed main() {
  ios::sync_with_stdio(0);
  cin.tie(0), cout.tie(0);
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  int c, t;
  cin >> c >> t;
  while (t--) {
    solve();
  }
}