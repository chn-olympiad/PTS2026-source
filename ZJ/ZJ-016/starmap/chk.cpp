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

int n, id[25][25], cnt = 0;
bool vis[400];
bitset<400> lb[400];
il bool ins(bitset<400> &x) {
  ForDown(i, n * (n - 1) / 2 - 1, 0) if (x[i]) {
    if (!vis[i]) {
      ForDown(j, i - 1, 0) if (x[j] && vis[j])
        x ^= lb[j];
      return lb[i] = x, vis[i] = true;
    }
    x ^= lb[i];
  }
  return false;
}

void Main() {
  cin >> n;
  For(i, 1, n) For(j, i + 1, n) id[i][j] = cnt++;
  For(i, 1, n) For(j, i + 1, n) For(k, j + 1, n) {
    bitset<400> tmp{};
    tmp[id[i][j]] = tmp[id[i][k]] = tmp[id[j][k]] = 1;
    if (ins(tmp))
      cerr << i << ' ' << j << ' ' << k << '\n';
  }
  For(i, 0, cnt - 1) if (vis[i]) {
    cerr << i << " | ";
    For(j, 0, cnt - 1) cerr << lb[i][j];
    cerr << '\n';
  }
}

}

int main() { Main(); }