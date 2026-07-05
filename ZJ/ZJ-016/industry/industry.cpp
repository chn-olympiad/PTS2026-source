#include <bits/stdc++.h>

using namespace std;

#define il inline
#define fi first
#define se second
#define mkp make_pair
#define eb emplace_back
#define ssz(x) ((signed)((x).size()))
#define beg2ed(x) x.begin(), x.end()
#define For(i, j, k) for (int i = (j); i <= (k); i++)
#define ForDown(i, j, k) for (int i = (j); i >= (k); i--)

namespace {

using ll = long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

template <typename T> il void cmin(T &x, const T &y) { x = min(x, y); }
template <typename T> il void cmax(T &x, const T &y) { x = max(x, y); }

constexpr int MAXN = 1e5 + 5;
int c, n, m;
string val[2005];
vector<int> T[MAXN];

namespace Sol1 {
int rt = 0, fa[MAXN], dep[MAXN];
vector<int> pth(int x, int y) {
  vector<int> A, B;
  while (x != y) {
    if (dep[x] >= dep[y])
      A.eb(x), x = fa[x];
    else
      B.eb(y), y = fa[y];
  }
  A.eb(x);
  A.insert(A.end(), B.rbegin(), B.rend());
  return A;
}
void solve() {
  For(i, 1, n) if (ssz(T[i]) == n - 1) {
    rt = i;
    break;
  }
  assert(rt);
  For(i, 1, n) if (i != rt)
    fa[i] = rt, dep[i] = 1;
  cin >> m;
  while (m--) {
    int s, t, ox, oy, r, ans = 0;
    cin >> s >> t >> ox >> oy >> r;
    vector<int> A = ox ? pth(s, t) : vector<int>{s};
    vector<int> B = oy ? pth(s, t) : vector<int>{t};
    for (int x : A)
      for (int y : B) {
        int rk = (x == rt) ? (y == rt ? 1 : 2) : (y == x ? 1 : (y == rt ? 2 : 3));
        // cerr << x << ' ' << y << ' ' << rk << '\n';
        ans += rk <= r;
      }
    cout << ans << '\n';
  }
}
}

namespace Sol2 {
int fa[MAXN], dep[MAXN];
void dfs(int x, int pre) {
  fa[x] = pre, dep[x] = dep[pre] + 1;
  for (int v : T[x])
    if (v != pre)
      dfs(v, x);
}
int LCA(int x, int y) {
  while (x != y) {
    if (dep[x] >= dep[y])
      x = fa[x];
    else
      y = fa[y];
  }
  return x;
}
void solve() {
  dfs(1, 0);
  cin >> m;
  while (m--) {
    int s, t, ox, oy, r;
    cin >> s >> t >> ox >> oy >> r;
    if (ox == 1 && oy == 1) {
      cout << dep[s] + dep[t] - 2 * dep[LCA(s, t)] + 1 << '\n';
    } else if (ox || oy) {
      cout << 1 << '\n';
    } else {
      cout << (s == t) << '\n';
    }
  }
}
}

void dfs1(int x, int pre) {
  vector<int> tmp;
  for (int v : T[x])
    if (v != pre)
      dfs1(v, x), tmp.eb(v);
  stable_sort(beg2ed(tmp), [&](int p, int q){
    return val[p] < val[q];
  });
  val[x] = "0";
  for (int v : tmp)
    val[x] += val[v];
  val[x] += "1";
}

void Main() {
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
  cin.tie(0)->sync_with_stdio(0);
  cin >> c >> n;
  For(i, 1, n - 1) {
    int u, v;
    cin >> u >> v, T[u].eb(v), T[v].eb(u);
  }
  if (c == 1)
    return Sol1::solve();
  else if (c == 2)
    return Sol2::solve();
  cin >> m;
  while (m--) {
    int s, t, ox, oy, r;
    cin >> s >> t >> ox >> oy >> r;
    dfs1(s, 0);
    int Ans = 1;
    For(j, 1, n) Ans += val[j] < val[t];
    cout << (Ans <= r) << '\n';
  }
}

}

int main() { return Main(), 0; }