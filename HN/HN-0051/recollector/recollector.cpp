#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

using namespace std;
using LL = long long;
using PII = pair<int, int>;
constexpr int kN = 5e3 + 2, kP = 998244353;

int Tc, T, n, inv[kN];
vector<int> e[kN];

int h[kN], cnt[kN], p[kN][kN];
int pre[kN][kN], sp[kN], suf[kN][kN], ss[kN], hv[kN];
void Dfs(int x, int fa) {
  for (int i = 0, v; i < e[x].size(); i++) {
    if (int v = e[x][i]; v == fa)
      e[x].erase(e[x].begin() + i), i--;
    else
      Dfs(v, x), h[x] = max(h[x], h[v] + 1);
  }
  if (e[x].empty()) {
    p[x][1] = 1, h[x] = 1;
    return;
  }
  e[x].insert(e[x].begin(), 0);
  pre[0][0] = 1;
  for (int i = 1; i < e[x].size(); i++)  {
    int v = e[x][i];
    assert(v != fa);
    sp[i] = sp[i - 1] + h[v];
    fill_n(pre[i], sp[i] + 1, 0);
    for (int k = 0; k <= sp[i - 1]; k++) {
      for (int j = 1; j <= h[v]; j++)
        pre[i][j + k] = (pre[i][j + k] + 1ll * pre[i - 1][k] * p[v][j]) % kP;
    }
  }

  fill_n(suf[e[x].size()], n + 1, 0);
  suf[e[x].size()][0] = 1, ss[e[x].size()] = 0;
  for (int i = e[x].size() - 1; i >= 1; i--) {
    int v = e[x][i];
    ss[i] = ss[i + 1] + h[v];
    fill_n(suf[i], ss[i] + 1, 0);
    for (int k = 0; k <= ss[i + 1]; k++) {
      for (int j = 1; j <= h[v]; j++)
        suf[i][j + k] = (suf[i][j + k] + 1ll * suf[i + 1][k] * p[v][j]) % kP;
    }

    int sz = sp[i - 1] + ss[i + 1];
    fill_n(cnt, sz + 1, 0);
    for (int j = 0; j <= sp[i - 1]; j++) {
      for (int k = 0; k <= ss[i + 1]; k++)
        cnt[j + k] = (cnt[j + k] + 1ll * pre[i - 1][j] * suf[i + 1][k]) % kP;
    }
    // cerr << x << ' ' << v << ' ' << i << ' ' << e[x].size() << '\n';
    // for (int k = 0; k <= sz; k++)
    //   cerr << cnt[k] << ' ';
    // cerr << '\n';
    for (int j = 1; j <= h[v]; j++)
      for (int k = 0; k <= sz; k++) {
        int w = 1ll * p[v][j] * cnt[k] % kP * j % kP * inv[j + k] % kP;
        hv[v] = (hv[v] + w) % kP;
        p[x][j + 1] = (p[x][j + 1] + w) % kP;
      }
  }
  // cout << x << ": ";
  // for (int i = 1; i <= h[x]; i++)
  //   cout << p[x][i] << ' ';
  // cout << '\n';
}

int ans;
void Get(int x, int w) {
  ans = (ans + w) % kP;
  for (int i = 1; i < e[x].size(); i++)
    Get(e[x][i], (w + 1 - hv[e[x][i]] + kP) % kP);
}

int main() {
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  cin.tie(0)->sync_with_stdio(0);
  inv[1] = 1;
  for (int i = 2; i < kN; i++)
    inv[i] = 1ll * (kP - kP / i) * inv[kP % i] % kP;
  assert(inv[2] * 2 % kP == 1);

  for (cin >> Tc >> T; T--;) {
    cin >> n;
    for (int i = 1, u, v; i < n; i++) {
      cin >> u >> v;
      e[u].push_back(v), e[v].push_back(u);
    }
    Dfs(1, 0), Get(1, 0);
    cout << ans << '\n', ans = 0;

    for (int i = 1; i <= n; i++) {
      e[i].clear();
      fill_n(p[i], h[i] + 1, 0), h[i] = hv[i] = 0;
    }
  }
  return 0;
}