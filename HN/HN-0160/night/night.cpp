// recollector
// start coding at: 10:45

#include<bits/stdc++.h>
#define rep(i,l,r) for (int i = l; i <= r; i ++)
#define rrp(i,l,r) for (int i = l; i >= r; i --)
using namespace std;
const int N = 505;

int n, m, a[N], b[N];
vector<int> op;

bool dfs(vector<int> a) {
  if (a.size() == m) {
    bool flg = 1;
    rep (i, 1, m) flg &= (a[i - 1] == b[i]);
    return flg;
  }
  vector<int> vec;
  int s = a[0] ^ a[1];
  rep (i, 2, a.size() - 1) 
    vec.push_back(a[i]);
  vec.push_back(s);
  if (dfs(vec)) return op.push_back(1), 1;
  vec.clear();
  int l = a.size() - 1;
  s = a[l] ^ a[l - 1];
  vec.push_back(s);
  rep (i, 0, l - 2) vec.push_back(a[i]);
  if (dfs(vec)) return op.push_back(2), 1;
  return 0;
}

void fakemain() {
  op.clear();
  cin >> n >> m;
  rep (i, 1, n) cin >> a[i];
  rep (i, 1, m) cin >> b[i];
  if (m == 1) {
    int t = 0;
    rep (i, 1, n) t ^= a[i];
    if (t == b[1]) {
      cout << "Yes\n";
      rep (i, 1, n - 1) cout << "1 ";
      cout << '\n';
    }
    cout << "No\n";
    return ;
  }
  vector<int> c;
  rep (i, 1, n) c.push_back(a[i]);
  if (dfs(c)) {
    reverse(op.begin(), op.end());
    cout << "Yes\n";
    for (auto i : op) cout << i << ' ';
    cout << '\n';
  } else {
    cout << "No\n";
  }
}
 
signed main() {
  ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  int c, T = 1;
  cin >> c >> T;
  while (T --) fakemain();
  return 0;
}
