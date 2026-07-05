#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int mod = 998244353;
void Add(int &x, ll y) { x = (x + y) % mod; } 
int Pow(int x, int y) {
  int b = x, r = 1;
  for(; y; b = (ll)b * b % mod, y /= 2) {
    if(y & 1) r = (ll)r * b % mod;
  }
  return r;
}

const int kN = 5005;
int n, ans;
int inv[kN];
int siz[kN];
vector<int> tr[kN];
int f[kN][kN], g[kN][kN], tmp[kN], tmp2[kN];

void Init(int N = kN - 2) {
  inv[1] = 1;
  for(int i = 2; i <= N; i++) {
    inv[i] = mod - (ll)mod / i * inv[mod % i] % mod;
  }
}

void DFS(int x, int fa) {
  siz[x] = 1;
  g[x][0] = 1;
  for(int to : tr[x]) {
    if(to != fa) DFS(to, x);
  }
  for(int to : tr[x]) {
    if(to == fa) continue;
    memset(tmp, 0, sizeof(tmp));
    for(int i = 0; i <= siz[x]; i++) {
      for(int j = 1; j <= siz[to]; j++) {
        Add(tmp[i + j], (ll)g[x][i] * f[to][j]);
      }
    }
    memcpy(g[x], tmp, sizeof(g[x]));
    siz[x] += siz[to];
  }
  if(siz[x] == 1) {
    f[x][1] = 1;
    return ;
  }
  for(int to : tr[x]) {
    if(to == fa) continue;
    memset(tmp, 0, sizeof(tmp));
    memcpy(tmp2, g[x], sizeof(tmp2));
    int up = siz[to];
    while(up && !f[to][up]) up--;
    if(!up) continue;
    int upv = Pow(f[to][up], mod - 2);
    for(int i = siz[x] - siz[to] + up; i >= up; i--) {
      tmp[i - up] = (ll)tmp2[i] * upv % mod;
      for(int j = 0; j <= up; j++) {
        Add(tmp2[i - up + j], (ll)(mod - tmp[i - up]) * f[to][j]);
      }
    }
    for(int len = 1; len <= siz[to]; len++) {
      if(!f[to][len]) continue;
      for(int oth = 0; oth <= siz[x] - siz[to]; oth++) {
        if(!tmp[oth]) continue;
        int pro = (ll)len * inv[oth + len] % mod;
        Add(f[x][len + 1], (ll)f[to][len] * tmp[oth] % mod * pro);
        Add(ans, (ll)(mod + 1 - pro) * f[to][len] % mod * tmp[oth] % mod * siz[to]);
      }
    }
  }
}

void Solve() {
  cin >> n;
  ans = 0;
  fill_n(tr, n + 3, vector<int> {});
  memset(f, 0, sizeof(f));
  memset(g, 0, sizeof(g));
  memset(siz, 0, sizeof(siz));
  for(int i = 1; i < n; i++) {
    int u, v;
    cin >> u >> v;
    tr[u].push_back(v);
    tr[v].push_back(u);
  }
  DFS(1, 0);
  cout << ans << "\n";
}

int main() {
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  ios::sync_with_stdio(0), cin.tie(0);
  Init();
  int c, t;
  cin >> c >> t;
  while(t--) Solve();
  return 0;
}