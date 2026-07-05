#include <bits/stdc++.h>
using namespace std;
typedef long long LL;
constexpr int N = 5000;
constexpr int mod = 998244353;
constexpr int getmod(int x) {
	return x >= mod ? x - mod : x;
}
constexpr int qpow(int a, int b) {
	int ret = 1;
	for (; b; b >>= 1) {
		if (b & 1) ret = (LL)ret * a % mod;
		a = (LL)a * a % mod;
	}
	return ret;
}
constexpr int Inv(int a) {
	return qpow(a, mod - 2);
}
int inv[N + 5];
int t;
int n;
class graph {
	private:
	int idx;
	public:
	int head[N + 5];
	struct edge {
		int nxt, v;
	} e[(N << 1) + 5];
	void init(int n) {
		memset(head + 1, 0, n << 2);
		idx = 0;
	}
	constexpr void add_dir(int u, int v) {
		e[++idx] = {head[u], v};
		head[u] = idx;
	}
	constexpr void add_udir(int u, int v) {
		add_dir(u, v), add_dir(v, u);
	}
} g;
int maxdep[N + 5], sz[N + 5];
int val[N + 5][N + 5], dp[N + 5], f[N + 5], tmp[N + 5], h[N + 5];
int res[N + 5];
int ans;
void dfs(int u, int fa = 0) {
	maxdep[u] = sz[u] = 1, res[u] = 0; 
	bool is_leaf = true;
	for (int i = g.head[u]; i; i = g.e[i].nxt) {
		int v = g.e[i].v;
		if (v == fa) continue;
		is_leaf = false;
		dfs(v, u);
		maxdep[u] = max(maxdep[u], maxdep[v] + 1);
		sz[u] += sz[v];
	}
	memset(val[u], 0, maxdep[u] + 1 << 2);
	if (is_leaf) {
		val[u][1] = 1;
		return;
	}
	int siz = 0;
	dp[0] = 1;
	for (int i = g.head[u]; i; i = g.e[i].nxt) {
		int v = g.e[i].v;
		if (v == fa) continue;
		memset(f, 0, siz + maxdep[v] + 1 << 2);
		for (int j = 0; j <= siz; j++)
			for (int k = 0; k <= maxdep[v]; k++)
				f[j + k] = (f[j + k] + (LL)dp[j] * val[v][k]) % mod;
		siz += maxdep[v];
		memcpy(dp, f, siz + 1 << 2);
	}
	for (int i = g.head[u]; i; i = g.e[i].nxt) {
		int v = g.e[i].v;
		if (v == fa) continue;
		memcpy(tmp, dp, siz + 1 << 2);
		int invx = Inv(val[v][maxdep[v]]);
		for (int j = siz; j >= maxdep[v]; j--) {
			int x = (LL)tmp[j] * invx % mod, l = j - maxdep[v];
			h[l] = x;
			for (int k = j; k >= l; k--)
				tmp[k] = getmod(tmp[k] - (LL)x * val[v][k - l] % mod + mod);
		}
		int tot = 0;
		for (int j = 0; j <= maxdep[v]; j++)
			for (int k = 0; k <= siz - maxdep[v]; k++) {
				int tmp = (LL)val[v][j] * h[k] % mod * j % mod * inv[j + k] % mod;
				val[u][j + 1] = getmod(val[u][j + 1] + tmp);
				tot = getmod(tot + tmp);
			}
		res[u] = (res[u] + (LL)sz[v] * tot) % mod;
	}
	res[u] = getmod(sz[u] - 1 - res[u] + mod);
	ans = getmod(ans + res[u]);
}
void solve() {
	ans = 0;
	cin >> n;
	g.init(n);
	for (int _ = 1; _ < n; _++) {
		int u, v;
		cin >> u >> v;
		g.add_udir(u, v);
	}
	dfs(1);
	cout << ans << '\n';
}
int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr), cout.tie(nullptr);
	inv[1] = 1;
	for (int i = 2; i <= N; i++)
		inv[i] = mod - (LL)mod / i * inv[mod % i] % mod;
	cin >> t, cin >> t;
	while (t--) solve();
	return 0;
}

