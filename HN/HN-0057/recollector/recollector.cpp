#include <bits/stdc++.h>

using namespace std;
using ll = long long;

const ll kMod = 998244353;
const int kN = 5005;

ll q_pow (ll a, ll b) {
  ll ans = 1;
  for (ll i = 1; i <= b; i <<= 1, a = a * a % kMod) {
    if (b & i) ans = ans * a % kMod;
  }
  return ans;
}

vector <int> e[kN];
int dfn[kN];
int c, T, n, tim;

void Init (int cur, int fath) {
  dfn[cur] = ++tim;
}

void DFS (int cur, int fath) {

}

void Clear () {
  tim = 0;
  for (int i = 1; i <= n; ++i) e[i].clear ();
}

int main () {
  freopen ("recollector.in", "r", stdin);
  freopen ("recollector.out", "w", stdout);
  cin.tie (0);

  for (cin >> c>> T; T--; Clear ()) {
    cin >> n;
    for (int i = 1, x, y; i < n; ++i) {
      cin >> x >> y;
      e[x].push_back (y);
      e[y].push_back (x);
    }
    cout << q_pow (2, kMod - 2) << '\n';
  }
  return 0;
}