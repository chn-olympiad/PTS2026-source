#include <algorithm>
#include <vector>

using namespace std;
using ll = long long;
using pii = pair<int, int>;

#ifdef LOCAL_IO
#include <iostream>
#else
#include <fstream>
const string FILENAME = "recollector";
ifstream cin(FILENAME + ".in");
ofstream cout(FILENAME + ".out");
#endif

constexpr int kN = 5001, kM = 998244353;

int tid, tt, n, f[kN][kN], g[kN], rf[kN], h[kN], iv[kN], sz[kN], ans;
vector<int> e[kN];

int inv(int a, int m = kM) { return a == 1 ? 1 : m - 1ll * inv(m % a, a) * m / a; }
void D(int x, int _f) {
  sz[x] = 1;
  if (e[x].size() == !!_f) {
    f[x][0] = 0, f[x][1] = 1, h[x] = 1;
    return;
  }
  f[x][0] = 1, h[x] = 0;
  for (int i : e[x]) {
    if (i == _f) {
      continue;
    }
    D(i, x), sz[x] += sz[i];
    for (int j = 0; j <= h[x]; ++j) {
      for (int k = 0; k <= h[i]; ++k) {
        g[j + k] = (g[j + k] + 1ll * f[x][j] * f[i][k]) % kM;
      }
    }
    h[x] += h[i], copy_n(g, h[x] + 1, f[x]), fill_n(g, h[x] + 1, 0);
  // cerr << "mid " << x << ':';
  // for (int i = 0; i <= h[x]; ++i) {
  //   cerr << f[x][i] << ' ';
  // }
  // cerr << endl;
  }
  int rh = 0;
  for (int i : e[x]) {
    if (i == _f) {
      continue;
    }
    int p = 0;
    for (; !f[i][p]; ++p) {
    }
    int _iv = inv(f[i][p]);
    for (int j = 0; j <= h[x] - h[i]; ++j) {
      int v = f[x][j + p];
      for (int k = 1; k <= min(j, h[i] - p); ++k) {
        v = (v - 1ll * g[j - k] * f[i][p + k] % kM + kM) % kM;
      }
      g[j] = 1ll * v * _iv % kM;
    }
    // cerr << i << ':';
    // for (int j = 0; j <= h[x] - h[i]; ++j) {
    //   cerr << g[j] << ' ';
    // }
    // cerr << endl;
    int s = 0;
    for (int j = 0; j <= h[x] - h[i]; ++j) {
      for (int k = p; k <= h[i]; ++k) {
        int v = 1ll * g[j] * f[i][k] % kM * k % kM * iv[j + k] % kM;
        s = (s + v) % kM;
        rf[k + 1] = (rf[k + 1] + v) % kM;
      }
    }
    ans = (ans + 1ll * (kM + 1 - s) * sz[i]) % kM;
    rh = max(rh, h[i] + 1);
    fill_n(g, h[x] - h[i] + 1, 0);
  }
  h[x] = rh, copy_n(rf, rh + 1, f[x]), fill_n(rf, rh + 1, 0);
  // cerr << x << ' ' << h[x] << ": ";
  // for (int i = 0; i <= h[x]; ++i) {
  //   cerr << f[x][i] << ' ';
  // }
  // cerr << endl;
}

int main() {
  cin.tie(0)->sync_with_stdio(0);
  iv[1] = 1;
  for (int i = 2; i < kN; ++i) {
    iv[i] = 1ll * (kM - kM / i) * iv[kM % i] % kM;
  }
  for (cin >> tid >> tt; tt--; ) {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
      e[i].clear();
    }
    for (int i = 1, x, y; i < n; ++i) {
      cin >> x >> y;
      e[x].push_back(y), e[y].push_back(x);
    }
    ans = 0;
    D(1, 0);
    cout << ans << '\n';
  }
  return 0;
}