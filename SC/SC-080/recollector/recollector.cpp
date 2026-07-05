#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int P = 998244353;
const int N = 5000;
int inv[N + 1], n, ans;
vector<int> e[N + 1];

void cal_inv() {
  inv[1] = 1;
  for (int i = 2; i <= N; i++) {
    inv[i] = P - (ll)P / i * inv[P % i] % P;
  }
  return;
}

int siz[N + 1], len[N + 1], f[N + 1][N + 1], g[N + 1][N + 1], gs[N + 1], h[N + 1], hs, t[N + 1], ts;

void cal(int x, int fa) {
  siz[x] = len[x] = 1;
  f[x][1] = e[x].size() == 1;
  vector<int> b(1, 0);
  for (int y : e[x]) {
    if (y != fa) {
      b.push_back(y);
      cal(y, x);
      siz[x] += siz[y];
      len[x] = max(len[x], len[y] + 1);
    }
  }
  g[b.size()][0] = 1;
  memset(g[b.size()] + 1, 0, n << 2);
  gs[b.size()] = 0;
  for (int i = b.size() - 1; i; i--) {
    int y = b[i];
    memset(g[i], 0, n + 1 << 2);
    for (int j = 0; j <= gs[i + 1]; j++) {
      for (int k = 1; k <= len[y]; k++) {
        g[i][j + k] = (g[i][j + k] + (ll)g[i + 1][j] * f[y][k]) % P;
      }
    }
    gs[i] = gs[i + 1] + len[y];
  }
  h[0] = 1;
  memset(h + 1, 0, n << 2);
  hs = 0;
  for (int i = 1; i < b.size(); i++) {
    int y = b[i];
    memset(t, 0, n + 1 << 2);
    for (int j = 0; j <= hs; j++) {
      for (int k = 0; k <= gs[i + 1]; k++) {
        t[j + k] = (t[j + k] + (ll)h[j] * g[i + 1][k]) % P;
      }
    }
    ts = hs + gs[i + 1];
    for (int j = 0; j <= ts; j++) {
      int res = 0;
      for (int k = 1; k <= len[y]; k++) {
        res = (res + (ll)f[y][k] * inv[j + k]) % P;
        f[x][k + 1] = (f[x][k + 1] + (ll)f[y][k] * t[j] % P * k % P * inv[j + k]) % P;
      }
      ans = (ans + (ll)res * j * siz[y] % P * t[j]) % P;
    }
    for (int j = hs; j >= 0; j--) {
      for (int k = 1; k <= len[y]; k++) {
        h[j + k] = (h[j + k] + (ll)h[j] * f[y][k]) % P;
      }
      h[j] = 0;
    }
    hs += len[y];
  }
  return;
}

void clr() {
  ans = 0;
  for (int i = 1; i <= n; i++) {
    e[i].clear();
  }
  memset(f, 0, sizeof(f));
  return;
}

int main() {
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  ios::sync_with_stdio(0);
  cin.tie(0);
  cal_inv();
  int _t;
  cin >> _t >> _t;
  while (_t--) {
    cin >> n;
    for (int i = 1; i < n; i++) {
      int x, y;
      cin >> x >> y;
      e[x].push_back(y);
      e[y].push_back(x);
    }
    cal(1, 0);
    cout << ans << "\n";
    clr();
  }
  return 0;
}