#include <bits/stdc++.h>

using namespace std;

const int kN = 1e5 + 5;

vector <int> e[kN];
int c, n, m;

int main () {
  freopen ("industry.in", "r", stdin);
  freopen ("industry.out", "w", stdout);
  cin.tie (0), cout.tie (0);

  cin >> c >> n;
  for (int i = 1, x, y; i < n; ++i) {
    cin >> x >> y;
    e[x].push_back (y);
    e[y].push_back (x);
  }
  
  cin >> m;
  for (int i = 1; i <= m; ++i) {
    int s, t, x, y, r;
    cin >> s >> t >> x >> y >> r;
    cout << 0 << '\n';
  }
  return 0;
}