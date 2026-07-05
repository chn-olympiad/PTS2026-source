#include <cstdint>
#include <iomanip>
#include <iostream>
#include <vector>
#define int int64_t
#define madd(__X__, __V__) (((__X__) += (__V__)) >= mod && ((__X__) -= mod))

using namespace std;

constexpr int N = 5010, mod = 998244353;

int quick_power(int base, int power) {
	int res = 1;
	for (; power; power >>= 1, base = base * base % mod)
		if (power & 1) res = res * base % mod;
	return res;
}

int getinv(int val) {
	return quick_power(val, mod - 2);
}

vector<int> e[N];
int f[N][N], ans, inv[N];
int n, dep[N], h[N], ev[N << 1], ne[N << 1], idx, siz[N];

void addedge(int u, int v) {
	++idx, ev[idx] = v, ne[idx] = h[u], h[u] = idx;
}

void dfsi(int u, int fat) {
	siz[u] = 1, dep[u] = 1;
	if (fat) e[fat].push_back(u);
	for (int i = h[u]; i; i = ne[i]) if (ev[i] != fat)
		dfsi(ev[i], u), siz[u] += siz[ev[i]], dep[u] = max(dep[u], dep[ev[i]] + 1);
}

void dfs(int u) {
	if (e[u].empty()) {
		for (int i = 0; i <= n; i++)
			f[u][i] = i == 1;
		return;
	}
	for (int v : e[u]) dfs(v);
	if (e[u].size() == 1) {
		f[u][1] = 0;
		for (int i = 2; i <= n; i++)
			f[u][i] = f[e[u][0]][i - 1];
		return;
	}
	static int g[N], th[2][N][N], h[N][N];
	int c = e[u].size();
	for (int i = 0; i <= n; i++) th[0][0][i] = f[e[u][0]][i];
	for (int i = 1; i < c; i++) {
		for (int j = 0; j <= n; j++) {
			th[0][i][j] = 0;
			for (int k = 0; k <= j; k++)
				madd(th[0][i][j], th[0][i - 1][k] * f[e[u][i]][j - k] % mod);
		}
	}
	th[1][c][0] = 1;
	for (int i = 1; i <= n; i++) th[1][c][i] = 0;
	for (int i = c - 1; ~i; i--) {
		for (int j = 0; j <= n; j++) {
			th[1][i][j] = 0;
			for (int k = 0; k <= j; k++)
				madd(th[1][i][j], th[1][i + 1][k] * f[e[u][i]][j - k] % mod);
		}
	}
	for (int i = 0; i <= n; i++) h[0][i] = th[1][1][i];
	for (int i = 1; i < c; i++) {
		for (int j = 0; j <= n; j++) {
			h[i][j] = 0;
			for (int k = 0; k <= j; k++)
				madd(h[i][j], th[0][i - 1][k] * th[1][i + 1][j - k] % mod);
		}
	}
	for (int i = 0; i < c; i++) {
		g[i] = 0;
		for (int j = 1; j <= n; j++)
			for (int k = j; k <= n; k++)
				madd(g[i], j * inv[k] % mod * h[i][k - j] % mod * f[e[u][i]][j] % mod);
	}
	f[u][1] = 0;
	for (int i = 2; i <= n; i++) {
		f[u][i] = 0;
		for (int j = 0; j < c; j++)
			for (int k = i - 1; k <= n; k++)
				madd(f[u][i], f[e[u][j]][i - 1] * (i - 1) % mod * inv[k] % mod * h[j][k - i + 1] % mod);
	}
	for (int i = 0; i < c; i++)
		madd(ans, (mod + 1 - g[i]) % mod * siz[e[u][i]] % mod);
}

signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(false);
	for (int i = 1; i < N; i++) inv[i] = getinv(i);
	cout << fixed << setprecision(3);
	int kase, T;
	cin >> kase >> T;
	while (T --> 0) {
		cin >> n;
		ans = idx = 0;
		for (int i = 1; i <= n; i++) h[i] = 0, e[i].clear();
		for (int i = 1, u, v; i < n; i++)
			cin >> u >> v, addedge(u, v), addedge(v, u);
		dfsi(1, 0), dfs(1);
		cout << ans << endl;
	}
	return 0;
}
