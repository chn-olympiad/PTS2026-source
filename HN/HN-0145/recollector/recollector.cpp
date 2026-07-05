#include <bits/stdc++.h>
#define ll long long

using namespace std;

const int N = 5005, mod = 998244353;

int n, siz[N], dep[N], b[N], s[N], sudep[N], len[N];

ll niyuan[N * 3];

ll f[N][N], ans; 

vector<int> v[N];

void init() {
  cin >> n;
  for (int x, y, i = 1; i < n; i++) {
    cin >> x >> y;
    v[x].push_back(y), v[y].push_back(x);
  }
}

void Dfs(int x, int fa) {
  siz[x] = 1, dep[x] = dep[fa] + 1, s[x] = dep[x], sudep[x] = 0, len[x] = 0;
  ans += dep[x] - 1;
  ans %= mod;
  for (int nx : v[x]) {
    if (nx == fa) {
      continue;
    }
    Dfs(nx, x);
    s[x] = max(s[x], s[nx]);
    sudep[x] += s[nx];
    siz[x] += siz[nx];
  }
  len[x] = s[x] - dep[x] + 1;
}

void get_ans(int x, int fa) {
  int mm = s[x] - dep[x] + 1;
  int h = 0;
  for (int nx : v[x]) {
    if (nx == fa) {
      continue;
    }
    get_ans(nx, x);
  }
  for (int nx : v[x]) {
    if (nx == fa) {
      continue;
    }
    b[++h] = nx;
  }
  if (s[x] == dep[x]) {
    f[x][1] = 1;
    return;
  }
  int m = sudep[x] - (h * dep[x]);
  ll Ldp[h + 3][m + 2];
  ll Rdp[h + 3][m + 2];
  memset(Ldp, 0, sizeof(Ldp));
  memset(Rdp, 0, sizeof(Rdp));
  Ldp[0][0] = 1;
  for (int i = 1; i <= h; i++) {
    int nx = b[i];
    for (int j = 1; j <= len[x]; j++) {
      if (f[nx][j] == 0) {
        continue;
      }
      for (int e = 0; e <= m - j; e++) {
        Ldp[i][e + j] += (f[nx][j] * Ldp[i - 1][e] % mod);
        Ldp[i][e + j] %= mod;
      }
    }
  }
  Rdp[h + 1][0] = 1;
  for (int i = h; i; i--) {
    int nx = b[i];
    for (int j = 1; j <= len[x]; j++) {
      if (f[nx][j] == 0) {
        continue;
      }
      for (int e = 0; e <= m - j; e++) {
        Rdp[i][e + j] += (f[nx][j] * Rdp[i + 1][e] % mod);
        Rdp[i][e + j] %= mod;
      }
    }
  }
  for (int l = 2; l <= mm; l++) {
    for (int i = 1; i <= h; i++) {
      int o = b[i];
      if (f[o][l - 1] == 0) {
        continue;
      }
      for (int j = 0; j <= m; j++) {
        ll cnt = 0;
        for (int e = 0; e <= j; e++) {
          cnt += Ldp[i - 1][e] * Rdp[i + 1][j - e] % mod;
          cnt %= mod;
        }
        ll tmp = cnt * f[o][l - 1] % mod * (l - 1) % mod * niyuan[l - 1 + j] % mod;
        ans = (ans + mod - (tmp * siz[o] % mod)) % mod;
        ans %= mod;
        f[x][l] += tmp;
        f[x][l] %= mod;
      }
    }
  }
}

void solve() {
  Dfs(1, 0);
  get_ans(1, 0); 
  cout << ans << "\n";
  ans = 0;
  memset(f, 0, sizeof(f));
  for (int i = 1; i <= n; i++) {
    v[i].clear();
  }
}

ll Qpw(ll x, ll y) {
  ll sum = 1;
  for (; y; y /= 2, x = x * x % mod) {
    if (y & 1) {
      sum = (sum * x % mod);
    }
  }
  return sum % mod;
}

int main() {
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  ios::sync_with_stdio(0);
  cin.tie(0), cout.tie(0);
  int c, T;
  cin >> c >> T;
  for (int i = 1; i <= (int)15000; i++) {
    niyuan[i] = Qpw(i, mod - 2);
  }
  for (; T--; init(), solve()) {
  }
  return 0;
}