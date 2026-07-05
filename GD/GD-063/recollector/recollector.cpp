#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using u64 = unsigned long long;
using u32 = unsigned;

#define rep(i, n) for (int i = 0; i < n; ++i)
#define rep1(i, n) for (int i = 1; i < n; ++i)
#define rep1n(i, n) for (int i = 1; i <= n; ++i)
#define repr(i, n) for (int i = ((n)-1); i >= 0; --i)
#define sz(v) (int)v.size()
#define ALL(v) v.begin(), v.end()
#define pb push_back
#define ins insert
using vi = vector<int>;
using vl = vector<ll>;

constexpr int N = 5005;
constexpr int mod = 998244353;
int n, ans, siz[N], iv[N];
vi g[N];
int f[N][N], a[N], b[N];

int power(int a, int b) {
  int ans = 1;
  while (b) {
    if (b & 1) ans = (ll)ans * a % mod;
    a = (ll)a * a % mod;
    b >>= 1;
  }
  return ans;
}

void dfs(int u, int fa) {
  siz[u] = 1;
  for (auto v : g[u])
    if (v != fa) {
      dfs(v, u);
      siz[u] += siz[v];
      ans += siz[v], ans %= mod;
    }
  if (siz[u] == 1) {
    f[u][1] = 1;
    return;
  }
  rep(i, siz[u]) a[i] = 0;
  a[0] = 1;
  int ns = 0;
  for (auto v : g[u])
    if (v != fa) {
      for (int i = ns; i >= 0; i--) {
        auto val = a[i];
        a[i] = 0;
        for (int j = 0; j <= siz[v]; j++) {
          a[i + j] = (a[i + j] + (ll)val * f[v][j]) % mod;
        }
      }
      ns += siz[v];
    }
  for (auto v : g[u])
    if (v != fa) {
      int p = 0;
      while (f[v][p] == 0) ++p;
      int ip = power(f[v][p], mod - 2);
      for (int i = 0; i <= ns - siz[v]; i++) {
        int sum = a[i + p];
        for (int j = p + 1; j <= siz[v] && i + p - j >= 0; j++) {
          sum = (sum - (ll)f[v][j] * b[i + p - j]) % mod;
        }
        if (sum < 0) sum += mod;
        b[i] = (ll)sum * ip % mod;
      }
      for (int i = 0; i <= ns - siz[v]; i++)
        for (int j = 1; j <= siz[v]; j++) {
          auto val = (ll)j * iv[i + j] % mod * b[i] % mod * f[v][j] % mod;
          ans = (ans - siz[v] * val) % mod;
          if (ans < 0) ans += mod;
          f[u][j + 1] = (f[u][j + 1] + val) % mod;
        }
    }
}

void solve() {
  cin >> n;
  rep1(i, n) {
    int u, v;
    cin >> u >> v;
    --u, --v;
    g[u].pb(v), g[v].pb(u);
  }
  ans = 0;
  dfs(0, -1);
  cout << ans << '\n';

  rep(i, n) for (int j = 0; j <= siz[i]; j++) f[i][j] = 0;
  rep(i, n) g[i].clear(), siz[i] = 0;
}

int main() {
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  ios::sync_with_stdio(false);
  cin.tie(0);

  iv[1] = 1;
  for (int i = 2; i <= 5000; i++) iv[i] = (ll)(mod - mod / i) * iv[mod % i] % mod;

  int c, t;
  cin >> c >> t;
  while (t--) {
    solve();
  }

  return 0;
}

// 10:15

/*
noi@noi-vm:~/day1/recollector$ /usr/bin/time -v ./sol <recollector7.in >my.out && cat my.out
        Command being timed: "./sol"
        User time (seconds): 0.88
        System time (seconds): 0.05
        Percent of CPU this job got: 100%
        Elapsed (wall clock) time (h:mm:ss or m:ss): 0:00.93
        Average shared text size (kbytes): 0
        Average unshared data size (kbytes): 0
        Average stack size (kbytes): 0
        Average total size (kbytes): 0
        Maximum resident set size (kbytes): 65720
        Average resident set size (kbytes): 0
        Major (requiring I/O) page faults: 0
        Minor (reclaiming a frame) page faults: 30041
        Voluntary context switches: 1
        Involuntary context switches: 6
        Swaps: 0
        File system inputs: 0
        File system outputs: 8
        Socket messages sent: 0
        Socket messages received: 0
        Signals delivered: 0
        Page size (bytes): 4096
        Exit status: 0
873482579
24221162
533965767
160335375
832211714
*/