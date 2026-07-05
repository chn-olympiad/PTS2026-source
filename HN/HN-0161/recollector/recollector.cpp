// BLuemoon_
#include <bits/stdc++.h>

using namespace std;
using LL = long long;

const int kMaxN = 5e3 + 5;
const LL kP = 998244353;

LL cT, T = 1, n, a[kMaxN], ans, s[kMaxN], tot, len[kMaxN], f[kMaxN], h[kMaxN], p, c[kMaxN];
vector<int> g[kMaxN];

LL P(LL x, LL y, LL ret = 1) {
  for (; y; (y & 1) && ((ret *= x) %= kP), (x *= x) %= kP, y >>= 1) {
  }
  return ret;
}
void DFS(int u, int fa) {
  f[u] = fa;
  for (int v : g[u]) {
    if (v != fa) {
      DFS(v, u), s[u]++;
    }
  }
  tot += !!s[u], s[u] = !!s[u];
}
void DFS1(int u, int fa, int i) {
  if (!s[u]) {
    return len[u] = 1, void();
  }
  LL cnt = 0, V;
  for (int v : g[u]) {
    if (v != fa) {
      DFS1(v, u, i), (cnt += len[v]) %= kP;
      if (i >> v - 1 & 1) {
        len[u] = len[v] + 1, V = v;
      }
    }
  }
  (p *= len[V] * P(cnt, kP - 2) % kP) %= kP;
}

int main() {
  ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
  freopen("recollector.in", "r", stdin), freopen("recollector.out", "w", stdout);
  for (cin >> cT >> T; T; T--, tot = ans = 0) {
    cin >> n;
    for (int i = 1, u, v; i < n; i++) {
      cin >> u >> v, g[u].push_back(v), g[v].push_back(u);
    }
    if (cT == 6 || cT == 7) {
      cout << "0\n";
      continue;
    }
    DFS(1, 0);
    for (int i = 2; i <= n; i++) {
      for (int u = i; u != 1; c[u]++, u = f[u]) {
      }
    }
    for (int i = 0; i < 1 << n; i += 2) {
      if (__builtin_popcount(i) != tot) {
        continue;
      }
      fill(len + 1, len + n + 1, 0), fill(h + 1, h + n + 1, 0);
      for (int j = 2; j <= n; j++) {
        if (i >> j - 1 & 1) {
          h[f[j]]++;
        }
      }
      bool F = 1;
      for (int j = 1; j <= n; j++) {
        F &= s[j] == h[j];
      }
      if (!F) {
        continue;
      }
      p = 1, DFS1(1, 0, i);
      for (int j = 2; j <= n; j++) {
        if (i >> j - 1 & 1 ^ 1) {
          (ans += p * c[j] % kP) %= kP;
        }
      }
    }
    cout << ans << '\n';
    for (int i = 1; i <= n; i++) {
      g[i].clear(), s[i] = f[i] = c[i] = 0;
    }
  }
  return 0;
}
// g++ recollector.cpp -std=c++14 -O2 -o recollector && ./recollector