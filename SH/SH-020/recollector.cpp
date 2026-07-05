#include <bits/stdc++.h>
using namespace std;

inline int read() {
	int res = 0;
	char ch = getchar();
	while (ch < '0' || ch > '9') ch = getchar();
	while (ch >= '0' && ch <= '9') res = (res << 3) + (res << 1) + (ch ^ 48), ch = getchar();
	return res;
}

#define endl '\n'

const int N = 5005, mod = 998244353;
inline void qmod(int &x) {
	(x >= mod) && (x -= mod);
}
int n, sz[N], mx[N], iv[N], f[N][N], g[N][N], h[N][N], ans;
vector<int> to[N];

inline void dfs(int u) {
	sz[u] = 1, mx[u] = 0;
	for (int v : to[u]) {
		to[v].erase(find(to[v].begin(), to[v].end(), u));
		dfs(v), sz[u] += sz[v], mx[u] = max(mx[u], mx[v]);
	}
	++mx[u];
	sort(to[u].begin(), to[u].end(), [&](int x, int y) -> bool {
		return sz[x] < sz[y];
	});
	if (sz[u] == 1) {
		f[u][1] = 1;
		return;
	}
	for (int i = 1; i <= mx[u]; ++i) f[u][i] = 0;
	int L = to[u].size(), s = 0;
	g[0][0] = 1;
	for (int i = 1; i <= L; ++i) {
		int v = to[u][i - 1];
		for (int j = 0; j <= s + mx[v]; ++j) g[i][j] = 0;
		for (int j = 0; j <= s; ++j)
			for (int k = 1; k <= mx[v]; ++k)
				g[i][j + k] = (g[i][j + k] + 1ll * g[i - 1][j] * f[v][k]) % mod;
		s += mx[v];
	}
	for (int i = 0; i <= s; ++i) h[L][i] = 1;
	for (int i = L; i >= 1; --i) {
		int v = to[u][i - 1];
		s -= mx[v];
		for (int j = 0; j <= s; ++j) h[i - 1][j] = 0;
		for (int j = 0; j <= s; ++j)
			for (int k = 1; k <= mx[v]; ++k)
				h[i - 1][j] = (h[i - 1][j] + 1ll * h[i][j + k] * f[v][k] % mod * j % mod * iv[j + k]) % mod;
	}
	for (int i = 1; i <= L; ++i) {
		int v = to[u][i - 1];
		for (int j = 0; j <= s; ++j)
			for (int k = 1; k <= mx[v]; ++k) {
				int p = 1ll * g[i - 1][j] * h[i][j + k] % mod * f[v][k] % mod * k % mod * iv[j + k] % mod;
				// cout << u << " -> " << v << " " << j << " " << k << " " << p << " " << g[i - 1][j] << " " << h[i][j + k] << endl;
				qmod(f[u][k + 1] += p), ans = (ans + 1ll * p * sz[v]) % mod;
			}
		s += mx[v];
	}
	// cout << u << " : ";
	// for (int i = 1; i <= mx[u]; ++i) cout << f[u][i] << " ";
	// cout << endl;
}
inline void solve() {
	n = read(), ans = 0;
	for (int i = 1; i <= n; ++i)
		vector<int>().swap(to[i]);
	iv[1] = 1;
	for (int i = 2; i <= n; ++i)
		iv[i] = 1ll * (mod - mod / i) * iv[mod % i] % mod;
	for (int i = 1, u, v; i < n; ++i) {
		u = read(), v = read();
		to[u].push_back(v);
		to[v].push_back(u);
	}
	dfs(1), ans = (mod - ans) % mod;
	for (int i = 2; i <= n; ++i) qmod(ans += sz[i]);
	cout << ans << endl;
}

signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	int c = read(), t = read();
	while (t--) solve();
	return 0;
}