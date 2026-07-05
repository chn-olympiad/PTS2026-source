#include<bits/stdc++.h>
#define rep(i,l,r) for (int i = l; i <= r; i ++)
#define rrp(i,l,r) for (int i = l; i >= r; i --)
using namespace std;
const int N = 5e5 + 5;

int n = 3e4, p[N];

void fakemain() {
  cout << "0 10\n";
  rep (i, 0, n - 1) p[i] = i;
  mt19937 rnd(time(0));
  rep (i, 1, 10) {
    shuffle(p, p + n, rnd);
    cout << n << '\n';
    rep (j, 0, n - 1) cout << p[j] << " \n"[j == n - 1];
  }
}

signed main() {
  ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
  // freopen("].in", "r", stdin);
  freopen("perm3.in", "w", stdout);
  int T = 1;
  // cin >> T;
  while (T --) fakemain();
  return 0;
}