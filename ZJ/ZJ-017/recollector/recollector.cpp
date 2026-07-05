#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef unsigned long long ull;

const int N = 5005;
const int mod = 998244353;

int c, T, n, inv[N];

vector<int> E[N];

int ans, siz0[N], siz[N], f[N][N], g[N], h[N], tmp[N];

template<typename _Tp>
inline void addmod(_Tp &x) {
	(x >= mod) && (x -= mod);
}

inline int qpow(int a, int b) {
	int res = 1;
	while (b) {
		if (b & 1) {
			res = (ull)res * a % mod;
		}
		a = (ull)a * a % mod;
		b >>= 1;
	}
	return res;
}

inline int qinv(int a) {
	return qpow(a, mod - 2);
}

inline void dfs(int fa, int u) {
	for (auto v: E[u]) {
		if (v == fa) {
			continue;
		}
		dfs(u, v);
	}
	siz0[u] = siz[u] = 1;
	memset(f[u], 0, sizeof(f[u]));
	memset(g, 0, sizeof(g));
	g[0] = 1;
	for (auto v: E[u]) {
		if (v == fa) {
			continue;
		}
		for (int j = 0; j < siz[u]; ++j) {
			tmp[j] = g[j];
			g[j] = 0;
		}
		for (int j = 0; j < siz[u]; ++j) {
			for (int k = 1; k <= siz[v]; ++k) {
				g[j + k] = (g[j + k] + (ull)tmp[j] * f[v][k]) % mod;
			}
		}
		siz[u] += siz[v];
		siz0[u] += siz0[v];
	}
	if (siz[u] == 1) {
		f[u][1] = 1;
		return;
	}
	for (auto v: E[u]) {
		if (v == fa) {
			continue;
		}
		for (int j = 0; j < siz[u]; ++j) {
			tmp[j] = g[j];
		}
		int t = qinv(f[v][siz[v]]);
		for (int j = siz[u] - siz[v] - 1; ~j; --j) {
			h[j] = (ull)tmp[j + siz[v]] * t % mod;
			for (int k = 1; k <= siz[v]; ++k) {
				tmp[j + k] = (tmp[j + k] + (ull)(mod - h[j]) * f[v][k]) % mod;
			}
		}
		for (int j = 0; j < siz[u] - siz[v]; ++j) {
			for (int k = 1; k <= siz[v]; ++k) {
				int p = (ull)h[j] * f[v][k] % mod * k % mod * inv[j + k] % mod;
				ans = (ans + (ull)p * (siz0[u] - siz0[v] - 1)) % mod;
				addmod(f[u][k + 1] += p);
			}
		}
	}
	while (!f[u][siz[u]]) {
		--siz[u];
	}
}

inline void solve() {
	cin >> n;
	if (n == 1) {
		cout << "0\n";
		return;
	}
	for (int i = 1; i <= n; ++i) {
		E[i].clear();
	}
	for (int i = 1; i < n; ++i) {
		int u, v;
		cin >> u >> v;
		E[u].emplace_back(v);
		E[v].emplace_back(u);
	}
	ans = 0;
	dfs(0, 1);
	cout << ans << "\n";
}

int main() {
	assert(freopen("recollector.in", "r", stdin));
	assert(freopen("recollector.out", "w", stdout));
	cin.tie(nullptr) -> sync_with_stdio(false);
	inv[1] = 1;
	for (int i = 2; i <= 5001; ++i) {
		inv[i] = (ull)(mod - mod / i) * inv[mod % i] % mod;
	}
	cin >> c >> T;
	while (T--) {
		solve();
	}
	return 0;
}
