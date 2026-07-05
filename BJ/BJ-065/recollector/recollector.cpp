#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
constexpr int N = 5005, mod = 998244353;
ll inv[N];
inline ll ksm(ll x, int y) {
	ll res = 1;
	while (y) {
		if (y & 1)
			res = res * x % mod;
		x = x * x % mod;
		y >>= 1;
	}
	return res;
}
vector<int> adj[N];
int mx[N], sz[N], dp[N][N];
int h[N], g[N][2];
inline void upd(int &x, int y) {
	unsigned t = x + y;
	x = min(t, t - mod);
}
int res;
void dfs(int p, int f) {
	sz[p] = 0;
	mx[p] = 1;
	for (int v : adj[p]) {
		if (v == f)
			continue;
		dfs(v, p);
		mx[p] = max(mx[p], mx[v] + 1);
		sz[p] += sz[v];
	}
	memset(dp[p], 0, sizeof(dp[p]));
	if (!sz[p])	{
		sz[p] = 1;
		dp[p][1] = 1;
		return ;
	}
	int sum = 0;
	memset(g, 0, sizeof(g));
	g[0][0] = 1;
	for (int v : adj[p]) {
		if (v == f)
			continue;
		for (int i = sum; ~i; i--) {
			ll val[2] = {g[i][0], g[i][1]};
			g[i][0] = g[i][1] = 0;
			for (int j = mx[v]; j; j--) {
				upd(g[i + j][0], val[0] * dp[v][j] % mod);
				upd(g[i + j][1], val[1] * dp[v][j] % mod);
				upd(g[i + j][1], val[0] * dp[v][j] % mod * j % mod * (sz[p] - sz[v]) % mod);
			}
		}
		sum += mx[v];
	}
	for (int i = 0; i <= sum; i++)
		upd(res, g[i][1] * inv[i] % mod);
	for (int v : adj[p]) {
		if (v == f)
			continue;
		ll mul = ksm(dp[v][mx[v]], mod - 2);
		// assert(dp[v][mx[v]]);
		for (int i = 0; i <= sum; i++)
			h[i] = g[i][0];
		for (int i = sum - mx[v]; ~i; i--) {
			ll now = h[i + mx[v]] * mul % mod;
			for (int j = 1; j <= mx[v]; j++) {
				upd(h[i + j], (mod - now) * dp[v][j] % mod);
				// cerr << v << ' ' << i + j << ',' << j << ' ' << now * dp[v][j] % mod << '\n';
				upd(dp[p][j + 1], now * dp[v][j] % mod * inv[i + j] % mod * j % mod);
			}
		}
	}
	// for (int i = 1; i <= mx[p]; i++)
	// 	cerr << p << ' ' << i << ' ' << dp[p][i] << '\n';
	++sz[p];
}
void work() {
	int n;
	cin >> n;
	for (int i = 1; i <= n; i++) {
		adj[i].clear();
		memset(dp[i], 0, sizeof(dp[i]));
		inv[i] = ksm(i, mod - 2);
	}
	for (int i = 1; i < n; i++) {
		int u, v;
		cin >> u >> v;
		adj[u].emplace_back(v);
		adj[v].emplace_back(u);
	}
	res = 0;
	dfs(1, 0);
	cout << res << '\n';
}
int main() {
	cin.tie(0)->sync_with_stdio(0);
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	int c, T;
	cin >> c >> T;
	while (T--)
		work();
	return 0;
}
