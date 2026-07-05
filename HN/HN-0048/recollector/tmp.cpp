#include <iostream>
#include <vector>

using namespace std;

void file () {
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
}

const int N = 500, kN = N + 5;
const int Mod = 998244353;

int cid;
int inv[kN];
int n, f[kN][kN];
vector<int> e[kN];

void fakemain () {
  cin >> n;
  for (int i = 1; i < n; ++i) {
    int u, v;
    cin >> u >> v;
    e[u].push_back(v);
    e[v].push_back(u);
  }
  
}

int main () {
  file();
  cin.tie(0)->sync_with_stdio(0);
  inv[1] = 1;
  for (int i = 2; i <= N; ++i) {
    inv[i] = (Mod - Mod / i) * inv[Mod % i] % Mod;
  }
  cin >> cid >> t;
  int t;
  fakemain();
  return 0; 
}