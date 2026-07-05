#include <iostream>
#include <vector> 
#include <algorithm> 

using namespace std;
using ll = long long;

void file () {
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
}

const int N = 5e3, kN = N + 5;
const int Mod = 998244353;

int cid, inv[kN];
int n;
vector<int> e[kN];
int ans;
int hig[kN], siz[kN];
int f[kN][kN], g[kN], _g[kN], t[kN], _t[kN], h[kN];

int qpow (int x, int y) {
  int res = 1;
  while (y) {
    if (y & 1) {
      res = ll(res) * x % Mod;
    }
    x = ll(x) * x % Mod;
    y >>= 1;
  }
  return res;
}

int get_inv (int x) {
  return qpow(x, Mod - 2);
}

void dfs (int u, int r) {
  hig[u] = 1;
  siz[u] = 1;
  vector<int> sons;
  for (auto v : e[u]) {
    if (v != r) {
      dfs(v, u);
      hig[u] = max(hig[u], hig[v] + 1);
      siz[u] += siz[v];
      ans = (ans + siz[v]) % Mod;
      sons.push_back(v);
    }
  }
  sort(sons.begin(), sons.end(), [&](int i, int j) -> bool {
    return hig[i] < hig[j]; 
  });
  if (sons.empty()) {
    f[u][1] = 1; 
    return;
  }
  int sum = 0, hat = 1; 
  g[0] = 0; 
  t[0] = 1;
  for (auto v : sons) {
    if (v != r) {
      for (int i = 0; i <= sum; ++i) {
        _g[i] = g[i];
        _t[i] = t[i];
      }
      for (int i = 0; i <= sum + hig[v]; ++i) {
        g[i] = 0; 
        t[i] = 0; 
      }
      for (int i = 0; i <= sum; ++i) {
        for (int k = 1; k <= hig[v]; ++k) {
          g[i + k] = (g[i + k] + ll(_g[i]) * i % Mod * inv[i + k] % Mod * f[v][k]) % Mod;
          g[i + k] = (g[i + k] + ll(k) * inv[i + k] % Mod * siz[v] % Mod * f[v][k] % Mod * _t[i]) % Mod;
          t[i + k] = (t[i + k] + ll(_t[i]) * f[v][k]) % Mod;
        }
      }
      sum += hig[v];
      hat = hig[v] + 1;
    }
  }
  for (int j = 1; j <= hig[u]; ++j) {
    f[u][j] = 0; 
  }
  for (auto v : sons) {
    if (v != r) {
      int dsum = sum - hig[v];
      for (int i = sum; ~i; --i) {
        _t[i] = t[i];
      }
      int tmp = get_inv(f[v][hig[v]]);
      for (int i = dsum; ~i; --i) {
        int val = ll(_t[i + hig[v]]) * tmp % Mod;
        h[i] = val;
        for (int j = hig[v]; j; --j) {
          _t[i + j] = (_t[i + j] + ll(Mod - val) * f[v][j]) % Mod;
        }
      }
      for (int i = 0; i <= dsum; ++i) {
        for (int j = 1; j <= hig[v]; ++j) {
          f[u][j + 1] = (f[u][j + 1] + ll(h[i]) * j % Mod * inv[i + j] % Mod * f[v][j]) % Mod;
        } 
      }
    }
  }
  for (int i = 0; i <= sum; ++i) {
    ans = (ans - g[i] + Mod) % Mod;
  }
}

void fakemain () {
  cin >> n;
  for (int i = 1; i <= n; ++i) {
    vector<int>().swap(e[i]);    
  }
  for (int i = 1; i < n; ++i) {
    int u, v;
    cin >> u >> v;
    e[u].push_back(v);
    e[v].push_back(u);
  }
  ans = 0, dfs(1, 0);
  cout << ans << '\n';
}

int main () {
  file();
  cin.tie(0)->sync_with_stdio(0);
  inv[1] = 1;
  for (int i = 2; i <= N; ++i) {
    inv[i] = ll(Mod - Mod / i) * inv[Mod % i] % Mod;
  }
  int t;
  cin >> cid >> t;
  while (t--) fakemain();
  return 0; 
}