#include <bits/stdc++.h>
#define F(i, l, r) for (int i = l; i <= r; i ++)
#define G(i, r, l) for (int i = r; i >= l; i --) 
using namespace std;
typedef long long LL;

template <typename T>
void Fmax(T &x, T y) { x = x < y ? y : x; }
template <typename T>
void Fmin(T &x, T y) { x = x > y ? y : x; }

int read() {
  int x = 0, p = 0;
  char c = getchar();
  while (c < '0' || c > '9')
  	p ^= (c == '-'), c = getchar();
  while ('0' <= c && c <= '9')
  	x = x * 10 + c - '0', c = getchar();
  return (p ? -x : x); 
}

const int N = 5007, MOD = 998244353;

auto fplus = [](int x, int y) { return x + y < MOD ? x + y : x + y - MOD; };
auto fminus = [](int x, int y) { return x < y ? x - y + MOD : x - y; };
auto Fplus = [](int &x, int y) { x = fplus(x, y); };
auto Fminus = [](int &x, int y) { x = fminus(x, y); };
int fpow(int x, int y = MOD - 2) {
  int ans = 1;
  for (; y; x = (LL) x * x % MOD, y >>= 1)
  	if (y & 1) ans = (LL) ans * x % MOD;
  return ans;
}

vector<int> e[N];
int n, f[N][N], dp[N][2], siz[N], iv[N], ans;

void dfs(int x, int pre) {
  if (e[x].size() - (pre > 0) == 0)
  	return Fplus(ans, f[x][1] = siz[x] = 1), void();
  int hs = 0;
  for (int i : e[x]) if (i != pre) {
  	dfs(i, x);
  	if (siz[i] > siz[hs]) hs = i;
  }
  F(i, 0, n) dp[i][0] = dp[i][1] = 0;
  dp[0][0] = 1;
  auto ins = [&](int u) {
  	F(i, 0, n) dp[i][1] = dp[i][0], dp[i][0] = 0;
  	F(i, 0, siz[x]) F(j, 1, siz[u])
  	  Fplus(dp[i + j][0], (LL) dp[i][1] * f[u][j] % MOD);
  	siz[x] += siz[u];
  };
  auto del = [&](int u) {
  	int id = 0, inv = 0;
  	F(i, 1, siz[u]) if (f[u][i]) { id = i; break; }
  	inv = fpow(f[u][id]);
  	F(i, 0, siz[x]) dp[i][1] = 0;
  	F(i, 0, siz[x] - id) {
  	  int tmp = dp[i + id][0];
  	  F(j, 1, min(i, siz[u] - id))
  	  	Fminus(tmp, (LL) f[u][j + id] * dp[i - j][1] % MOD);
  	  dp[i][1] = (LL) inv * tmp % MOD;
	}
  };
  auto calc = [&](int u) {
  	if (u != hs) del(u);
  	F(i, 1, siz[u]) if (f[u][i])
	  F(j, 0, siz[x] - (u == hs ? 0 : siz[u])) {
	  	int P = (LL) i * iv[i + j] % MOD * f[u][i] % MOD * dp[j][u != hs] % MOD;
	  	Fplus(f[x][i + 1], P), Fminus(ans, (LL) siz[u] * P % MOD);
	  }
  };
  for (int i : e[x]) if (i != pre && i != hs) ins(i);
  calc(hs), ins(hs);
  for (int i : e[x]) if (i != pre && i != hs) calc(i);
  if (pre) Fplus(ans, ++ siz[x]);
}

void solve() {
  n = read(), ans = 0;
  F(i, 1, n) e[i].clear(), siz[i] = 0, iv[i] = fpow(i);
  F(i, 1, n) F(j, 1, n) f[i][j] = 0;
  for (int i = 1, u, v; i < n; i ++) {
  	u = read(), v = read();
  	e[u].push_back(v), e[v].push_back(u);
  }
  dfs(1, 0);
  cout << ans << '\n';
}

int main() {
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  int c = read(), T = read();
  while (T --) solve();
  return 0;
}

