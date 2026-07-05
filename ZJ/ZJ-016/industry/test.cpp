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
string val[MAXN];
vector<int> T[MAXN];

void dfs1(int x, int pre) {
  vector<int> tmp;
  for (int v : T[x])
    if (v != pre)
      dfs1(v, x), tmp.eb(v);
  sort(beg2ed(tmp), [&](int p, int q){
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
  cin >> m;
  dfs1(1, 0);
  cerr << "ok\n"; 
  return;
  For(i, 1, m) {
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