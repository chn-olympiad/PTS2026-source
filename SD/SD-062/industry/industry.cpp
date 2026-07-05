#include<bits/stdc++.h>
#define fo(i,a,b) for(int i=(a);i<=(b);i++)
using namespace std;
constexpr int N = 1e5 + 5;
vector<int> G[N];
int n, m;
namespace sub1 {
int heart;
int f (int x, int y) {
  if (x == heart) {
    return (x == y) ? 1 : 2;
  } else {
    if (y == x)  return 1;
    if (y == heart)  return 2;
    return 3;
  }
}
void main() {

  fo (i, 1, n)  if (G[i].size() == n - 1)  heart = i;
  cin >> m;
  auto road = [] (int s, int t)->set<int> {
    if (s == t)  return {s};
    return {s, t, heart};
  };
  fo (i, 1, m) {
    int s, t, ox, oy, r;
    using Set = set<int>;
    cin >> s >> t >> ox >> oy >> r;
    Set X = ox ? road (s, t) : Set ({s}), Y = oy ? road (s, t) : Set ({t});
    int cnt = 0;
    for (int x : X)  for (int y : Y)
        cnt += f (x, y) <= r;
    cout << cnt << "\n";
  }
}
}
namespace sub34 {
void main() {
  fo (i, 1, n) sort (G[i].begin(), G[i].end() );
  cin >> m;
  auto find = [] (vector<int> V, int x) {
    return (*lower_bound (V.begin(), V.end(), x) )== x;
  };
  fo (i, 1, m) {
    int s, t, ox, oy, r;
    cin >> s >> t >> ox >> oy >> r;
    if (s == t || find (G[s], t) )
      cout << "1\n";
    else
      cout << "0\n";
  }
}
}
int main() {
  freopen ("industry.in", "r", stdin);
  freopen ("industry.out", "w", stdout);
  ios::sync_with_stdio (0);
  cin.tie (nullptr);
  int c;
  cin >> c >> n;
  fo (i, 1, n - 1) {
    int u, v;
    cin >> u >> v;
    G[u].push_back (v);
    G[v].push_back (u);
  }
  if (c == 1)  sub1::main();
  if (3 <= c && c <= 4)  sub34::main();
  return 0;
}
