#include <bits/stdc++.h>
#define F(i, a, b) for (int i = (a); i <= (b); ++i)
#define dF(i, a, b) for (int i = (a); i >= (b); --i)
using namespace std;
using i64 = long long;
using i128 = __int128;
using uint = unsigned int;
using u64 = unsigned long long;
using u128 = unsigned __int128;
using vec = vector<int>;
const int N = 2e3 + 5;
const int inf = 1e9;

int n, k, a[N], b[N];

void mianA() {
  cin >> n >> k;
  F(i, 1, n) { char c; cin >> c, a[i] = c - '0'; }
  F(m, n, 15) F(s, 0, (1 << m) - 1) {
    F(i, 1, m) b[i] = s >> i - 1 & 1;
    bool fl = 0;
    F(i, 1, m - n + 1) {
      bool gl = 1;
      F(j, 1, n) if (a[j] != b[i + j - 1]) gl = 0;
      if (gl) fl = 1;
    }
    if (!fl) continue;
    int cnt = 0;
    F(l, 1, m) F(r, l, m) {
      int p = min(n, r - l + 1);
      F(i, 1, min(n, r - l + 1))
        if (a[i] != b[l + i - 1])
          { p = i - 1; break; }
      if (p == min(n, r - l + 1)) { if (r - l + 1 < n) ++cnt; }
      else { if (b[l + p] < a[p + 1]) ++cnt; }
    }
    if (k == cnt) { F(i, 1, m) cout << b[i]; cout << "\n"; return ; }
  }
  cout << "Impossible\n";
}

int g[N], f[N][N];
void mianB() {
  cin >> n >> k;
  F(i, 1, n) { char c; cin >> c, a[i] = c - '0'; }
  F(i, 1, k) g[i] = g[i - 1] + min(n - 1, i);
  if (g[n] > k) return cout << "Impossible\n", void();
  F(i, 0, k) F(j, 0, k) f[i][j] = inf;
  F(i, n, k) if (g[i] <= k) f[0][g[i]] = i;
  F(i, 1, k) {
    F(j, 0, k) f[i][j] = f[i - 1][j];
    F(j, g[i], k) f[i][j] = min(f[i][j], f[i][j - g[i]] + i + 1);
  }
  if (f[k][k] >= inf) return cout << "Impossible\n", void();
  else {
    int ans = k;
    dF(i, k, 1) {
      while (1) {
        if (ans < g[i]) break;
        if (f[i][ans - g[i]] + i + 1 != f[i][ans]) break;
        ans -= g[i]; F(j, 1, i) cout << "0"; cout << "1";
      }
    }
    int p = 0; F(i, 1, k) if (g[i] == ans) p = i;
    F(i, 1, p) cout << "0"; cout << "\n";
  }
}

int main() {
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  ios::sync_with_stdio(0);
  cin.tie(0), cout.tie(0);
  int cid, _; cin >> cid >> _;
  while (_--) {
    if (cid <= 3) mianA();
    else if (cid <= 6) mianB();
  }
  return 0;
}