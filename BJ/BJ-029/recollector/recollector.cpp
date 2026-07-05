#include <bits/stdc++.h>
using namespace std;

const int N = 5005;
const int mod = 998244353;

int subid, T, n, ans, fac[N], ifac[N], inv[N], sz[N], dep[N], f[N][N], g[N][N], of[N], og[N], nf[N], ng[N], hf[N], hg[N];
vector<int> e[N];

int qpow(int x, int y) {
	int res = 1;
	while (y) {
		if (y & 1) {
			res = 1ll * res * x % mod;
		}
		x = 1ll * x * x % mod;
		y >>= 1;
	}
	return res;
}

void Add(int &x, int y) {
	x += y;
	if (x >= mod) {
		x -= mod;
	}
}

void Rdc(int &x, int y) {
	x -= y;
	if (x < 0) {
		x += mod;
	}
}

void dfs(int u, int fa) {
	int sd = 0;
	dep[u] = 1;
	sz[u] = 1;
	for (int v : e[u]) {
		if (v == fa) {
			continue;
		}
		dfs(v, u);
		dep[u] = max(dep[u], dep[v] + 1);
		sz[u] += sz[v];
		sd += dep[v];
	}
	if (dep[u] == 1) {
		f[u][1] = 1, g[u][1] = 0;
		return;
	}
	for (int j = 1; j <= sd; j++) {
		nf[j] = ng[j] = 0;
	}
	sd = 0;
	for (int v : e[u]) {
		if (v == fa) {
			continue;
		}
		if (!sd) {
			for (int j = 1; j <= dep[v]; j++) {
				nf[j] = f[v][j];
				ng[j] = g[v][j];
			}
		} else {
			for (int j = sd; j >= 1; j--) {
				for (int k = 1; k <= dep[v]; k++) {
					nf[j + k] = (nf[j + k] + 1ll * nf[j] * f[v][k]) % mod;
					ng[j + k] = (ng[j + k] + 1ll * nf[j] * g[v][k] + 1ll * ng[j] * f[v][k]) % mod;
				}
				nf[j] = ng[j] = 0;
			}
		}
		sd += dep[v];
	}
	for (int v : e[u]) {
		if (v == fa) {
			continue;
		}
		if (sd == dep[v]) {
			for (int j = 1; j <= dep[v]; j++) {
				f[u][j + 1] = f[v][j];
				g[u][j + 1] = g[v][j];
			}
			continue;
		}
		for (int j = 1; j <= sd; j++) {
			hf[j] = nf[j], hg[j] = ng[j];
		}
		int p = 1;
		while (p <= dep[v] && !f[v][p]) {
			p++;
		}
		if (!f[v][p]) {
			continue;
		}
		int c = qpow(f[v][p], mod - 2);
		for (int j = 1; j <= sd - dep[v]; j++) {
			of[j] = 1ll * c * hf[j + p] % mod;
			int w = hg[j + p];
			Rdc(w, 1ll * g[v][p] * of[j] % mod);
			og[j] = 1ll * c * w % mod;
			for (int k = p; k <= dep[v]; k++) {
				Rdc(hf[j + k], 1ll * of[j] * f[v][k] % mod);
				Rdc(hg[j + k], (1ll * of[j] * g[v][k] + 1ll * og[j] * f[v][k]) % mod);
			}
		}
		for (int j = p; j <= dep[v]; j++) {
			for (int k = 1; k <= sd - dep[v]; k++) {
				f[u][j + 1] = (f[u][j + 1] + 1ll * f[v][j] * of[k] % mod * j % mod * inv[j + k]) % mod;
				int w = 0;
				w = (w + 1ll * g[v][j] * of[k]) % mod;
				w = (w + 1ll * f[v][j] * og[k]) % mod;
				w = (w + 1ll * f[v][j] * of[k] % mod * (sz[u] - sz[v] - 1)) % mod; 
				g[u][j + 1] = (g[u][j + 1] + 1ll * w * j % mod * inv[j + k]) % mod;
			}
		}
	}
}

void work(int cid) {
	cin >> n;
	for (int u = 1; u <= n; u++) {
		e[u].clear();
		for (int i = 1; i <= n; i++) {
			f[u][i] = g[u][i] = 0;
		}
	}
	for (int i = 1; i < n; i++) {
		int u, v;
		cin >> u >> v;
		e[u].emplace_back(v);
		e[v].emplace_back(u);
	}
	dfs(1, 0);
	ans = 0;
	for (int i = 1; i <= dep[1]; i++) {
		Add(ans, g[1][i]);
	}
	cout << ans << '\n';
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	n = 5000;
	fac[0] = 1;
	for (int i = 1; i <= n; i++) {
		fac[i] = 1ll * fac[i - 1] * i % mod;
	}
	ifac[n] = qpow(fac[n], mod - 2);
	for (int i = n; i >= 1; i--) {
		ifac[i - 1] = 1ll * ifac[i] * i % mod;
	}
	for (int i = 1; i <= n; i++) {
		inv[i] = 1ll * ifac[i] * fac[i - 1] % mod;
	}
	cin >> subid >> T;
	for (int cid = 1; cid <= T; cid++) {
		work(cid);
	}

	return 0;
}