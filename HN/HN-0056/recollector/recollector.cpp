#include <iostream>
#include <vector>
#define mod 998244353
using namespace std;
using ll = long long;
const int maxn = 5010;
int C, T;
int n, d[maxn];
vector <int> e[maxn];
ll f[maxn][maxn];
ll ans, siz[maxn];
ll p[maxn][maxn], q[maxn][maxn], g[maxn];
ll Pow (ll x, ll y) {
  if (y == 1) return x;
  ll t = Pow (x, y >> 1);
  if (y & 1) return t * t  % mod * x % mod;
  return t * t % mod;
}
ll I (ll x) {return Pow (x, mod - 2);}
void dfs (int x, int fa) {
  for (int i = 0; i < e[x].size (); i++) {
    if (e[x][i] == fa) {e[x].erase (e[x].begin () + i); break;}
  }
  siz[x] = 1;
  d[x] = 0;
  int m = 0;
  for (int y : e[x]) {
    if (y != fa) {
      dfs (y, x);
      siz[x] += siz[y];
      d[x] = max (d[x], d[y]);
      m += d[y];
    }
  }
  d[x]++;
  if (!e[x].size ()) {
    f[x][1] = 1;
    return;
  } else if (e[x].size () == 1) {
    for (int j = 1; j < d[x]; j++) f[x][j + 1] = f[e[x][0]][j];
    return;
  }

  for (int i = 0; i < e[x].size (); i++)
    for (int j = 0; j <= m;j++)
      p[i][j] = q[i][j] = 0;
  for (int j = 0; j <= m; j++) {
    p[0][j] = f[e[x][0]][j];
    q[e[x].size () - 1][j] = f[e[x].back ()][j];  
  }
  for (int i = 1; i < e[x].size (); i++) {
    int y = e[x][i];
    for (int j = 0; j <= m; j++) {
      for (int k = 0; k + j <= m; k++) {
        p[i][j + k] = (p[i][j + k] + p[i - 1][j] * f[y][k] % mod) % mod;
      }
    }
  }
  for (int i = e[x].size () - 2; i >= 0; i--) {
    int y = e[x][i];
    for (int j = 0; j <= m; j++) {
      for (int k = 0; k + j <= m; k++) {
        q[i][j + k] = (q[i][j + k] + q[i + 1][j] * f[y][k] % mod) % mod;
      }
    }
  }
  for (int i = 0; i < e[x].size (); i++) {
    int y = e[x][i];
    if (i == 0) {
      for (int j = 0; j <= m; j++) g[j] = q[i + 1][j];
    } else if (i == e[x].size () - 1) {
      for (int j = 0; j <= m; j++) g[j] = p[i - 1][j];
    } else {
      fill (g, g + m + 1, 0);
      for (int j = 0; j <= m; j++) {
        for (int k = 0; k + j <= m; k++) {
          g[j + k] = (g[j + k] + p[i - 1][j] * q[i + 1][k] % mod) % mod;
        }
      }
    }
    ll sum = 0;
    for (int j = 1; j <= d[y]; j++) {
      for (int k = 0; k <= m; k++) {
        f[x][j + 1] = (f[x][j + 1] + f[y][j] * g[k] % mod * j % mod * I (j + k) % mod) % mod;
        sum = (sum + f[y][j] * g[k] % mod * j % mod * I (j + k) % mod) % mod;
      }
    }
    ans = (ans + (1ll - sum + mod) % mod * siz[y] % mod) % mod;
  }
}
void init () {
  for (int i = 1; i <= n; i++) {
    d[i] = siz[i] = 0 ;
    for (int j = 0; j <= n; j++) f[i][j] = 0;
    e[i].clear ();
  }ans = 0;
}

int main () {
  freopen ("recollector.in", "r", stdin);
  freopen ("recollector.out", "w", stdout);
  cin.tie (0)->sync_with_stdio (false);
  cin >> C >> T;
  while (T--) {
    cin >> n;
    init ();
    for (int i = 1; i < n; i++) {
      int u, v; cin >> u >> v;
      e[u].push_back (v);
      e[v].push_back (u);
    }
    dfs (1, 0);
    // for (int i = 1; i <= n; i ++) {
    //   for (int j = 1; j <= d[i]; j++) cout << f[i][j] << ' ' ;
    //   cout << endl;
    // }
    cout << ans << '\n';
  }
  return 0;
}