#include <bits/stdc++.h>

const int N = 5000 + 7, mod = 998244353;
long long modpow(long long a, long long b) {
	long long res = 1;
	while (b) {
		if (b & 1)
			res = res * a % mod;
		a = a * a % mod;
		b >>= 1;
	}
	return res;
}

int n;
int head[N], nxt[N * 2], to[N * 2], edge_cnt;
void init() {
	memset(head, -1, (n + 1) * sizeof(int));
	edge_cnt = 0;
} 
void add_edge(int u, int v) {
	nxt[edge_cnt] = head[u];
	to[edge_cnt] = v;
	head[u] = edge_cnt++;
}

long long inv[N];
long long f[N][N], g[N][N], t[N], h[N], ans;
int siz[N];
void dfs(int u, int fa) {
	siz[u] = 1, g[u][0] = 1, g[u][1] = 0;
	for (int i = head[u]; ~i; i = nxt[i]) {
		int v = to[i];
		if (v == fa) continue;
		dfs(v, u);
		for (int j = 0; j <= siz[u]; ++j)
			t[j] = g[u][j];
		for (int j = 0; j <= siz[u] + siz[v]; ++j)
			g[u][j] = 0;
		for (int j = 0; j <= siz[u]; ++j)
			for (int k = 0; k <= siz[v]; ++k)
				g[u][j + k] = (g[u][j + k] + t[j] * f[v][k]) % mod;
		siz[u] += siz[v];
	}
//	std::cout << u << " " << fa << std::endl;
	memset(f[u], 0, (siz[u] + 1) * sizeof(long long));
	if (nxt[head[u]] == -1)
		return f[u][1] = 1, void();
	int b = siz[u];
	while (!g[u][b])
		--b;
	for (int i = head[u]; ~i; i = nxt[i]) {
		int v = to[i];
		if (v == fa) continue;
		for (int j = 0; j <= b; ++j)
			t[j] = g[u][j];
		int a = siz[v];
		while (!f[v][a])
			--a;
//		std::cout << "b" << b << " " << a << std::endl;
		long long iv = modpow(f[v][a], mod - 2);
		for (int j = b; j >= a; --j) {
			h[j - a] = iv * t[j] % mod;
			for (int k = 0; k <= a; ++k)
				t[j - a + k] = (t[j - a + k] - f[v][k] * h[j - a] % mod + mod) % mod;
		}
		long long res = 0;
		for (int j = 0; j <= b - a; ++j)
			for (int k = 0; k <= a; ++k) {
				long long p = h[j] * f[v][k] % mod * k % mod * inv[j + k] % mod;
				res = (res + p) % mod;
//				std::cout << "a" << k << " " << p << std::endl;
				f[u][k + 1] = (f[u][k + 1] + p) % mod;
			}
		ans = (ans + (mod + 1 - res) * siz[v]) % mod;
	}
}

void solve() {
	std::cin >> n; init(), ans = 0;
	for (int i = 1, u, v; i < n; ++i) {
		std::cin >> u >> v; add_edge(u, v), add_edge(v, u);
	}
	dfs(1, 0);
	std::cout << ans << "\n";
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	
	std::ios::sync_with_stdio(false), std::cin.tie(nullptr);
	int _, t;
	std::cin >> _ >> t;
	for (int i = 1; i < N; ++i)
		inv[i] = modpow(i, mod - 2);
	while (t--)
		solve();
}
