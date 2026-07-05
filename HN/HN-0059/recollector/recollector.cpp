#include <bits/stdc++.h>

using namespace std;

const int N = 5005, P = 998244353;

int t, n, sz[N], f[N][N], g[N][N], h[N], p[N], I[N], rs;
vector<int> e[N];

void F(int x, int y) {
  int su = 0;
  sz[x] = 1;
  if (e[x].size() == 1 && y || !e[x].size()) {
    f[x][1] = g[x][1] = 1;
  } else {
    g[x][0] = 1;
  }
  for (int i : e[x]) {
    if (i != y) {
      F(i, x);
      for (int j = 1; j <= sz[x]; j++) {
        for (int k = 1; k <= sz[i]; k++) {
          h[j] = (h[j] + 1ll * f[x][j] * g[i][k] + 1ll * f[i][k] * g[x][j]) % P;
          p[j] = (p[j] + 1ll * g[x][j] * g[i][k]) % P;
        }
      }
      for (int k = 1; k <= sz[i]; k++) {
        h[k] = (h[k] + 1ll * g[i][k] * f[x][0] + 1ll * f[i][k] * g[x][0]) % P;
        h[0] = (h[k] + 1ll * g[i][k] * f[x][0] + 1ll * f[i][k] * g[x][0]) % P;
        su = (su + 1ll * (sz[i] + 1) * f[i][k] * g[x][0]) % P;
        p[k] = (p[k] + 1ll * g[i][k] * g[x][0]) % P;
        p[0] = (p[0] + 1ll * g[i][k] * g[x][0]) % P;
      }
      sz[x] += sz[i];
      for (int k = 0; k <= sz[x]; k++) {
        f[x][k] = h[k];
        g[x][k] = p[k];
        h[k] = p[k] = 0;
      }
      g[x][0] = 1;
    }
  }
  if (!(e[x].size() == 1 && y || !e[x].size())) {
    for (int k = 1; k <= sz[x]; k++) {
      h[k] = f[x][k];
      p[k] = g[x][k];
    }
    for (int k = 0; k <= sz[x]; k++) {
      f[x][k + 1] = h[k];
      g[x][k + 1] = p[k];
      h[k] = p[k] = 0;
    }
  }
  rs = (rs + su) % P;
}

int inv(int x, int y = P) {
  return x == 1 ? 1 : y - 1ll * y * inv(y % x, x) / x;
}

int main() {
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  cin.tie(0)->ios::sync_with_stdio(0);
  for (int i = 1; i <= n; i++) {
    I[i] = inv(i);
  }
  for (cin >> t >> t; t--; rs = 0) {
    cin >> n;
    for (int i = 1, x, y; i < n; i++) {
      cin >> x >> y;
      e[x].push_back(y);
      e[y].push_back(x);
    }
    F(1, 0);
    cout << rs << '\n';
    for (int i = 1; i <= n; i++) {
      e[i].clear();
      fill(f[i], f[i] + n + 1, 0);
      fill(g[i], g[i] + n + 1, 0);
    }
  }
  return 0;
}
/*
g++ recollector.cpp -o recollector -std=c++14 -O2 && ./recollector


*/