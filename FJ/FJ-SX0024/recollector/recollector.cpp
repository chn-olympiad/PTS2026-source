#include <bits/stdc++.h>
using namespace std;
const int Mod = 998244353;
const int N = 5e3 + 7;

struct Graph {
	vector<int> e[N];

	inline void clear(int n) {
		for (int i = 1; i <= n; ++i)
			e[i].clear();
	}

	inline void insert(int u, int v) {
		e[u].emplace_back(v);
	}
} G;

int f[N][N], siz[N], inv[N];

int n, ans;

inline int add(int x, int y) {
	x += y;

	if (x >= Mod)
		x -= Mod;

	return x;
}

inline int dec(int x, int y) {
	x -= y;

	if (x < 0)
		x += Mod;

	return x;
}

void dfs(int u, int fa) {
	memset(f[u] + 1, 0, sizeof(int) * n);
	siz[u] = 1;

	if (fa ? G.e[u].size() == 1 : G.e[u].empty()) {
		f[u][1] = 1;
		return;
	}

	if (fa)
		G.e[u].erase(find(G.e[u].begin(), G.e[u].end(), fa));

	for (int v : G.e[u])
		dfs(v, u), siz[u] += siz[v];

	int m = G.e[u].size();
	vector<int> presiz(m + 1), sufsiz(m + 1);
	vector<vector<int> > pre(m + 1, vector<int>(siz[u])), suf(m + 1, vector<int>(siz[u]));
	pre[0][0] = 1;

	for (int i = 0; i < m; ++i) {
		int v = G.e[u][i];

		for (int j = 0; j <= presiz[i]; ++j)
			for (int k = 1; k <= siz[v]; ++k)
				pre[i + 1][j + k] = add(pre[i + 1][j + k], 1ll * pre[i][j] * f[v][k] % Mod);

		presiz[i + 1] = presiz[i] + siz[v];
	}

	suf[m][0] = 1;

	for (int i = m - 1; ~i; --i) {
		int v = G.e[u][i];

		for (int j = 0; j <= sufsiz[i + 1]; ++j)
			for (int k = 1; k <= siz[v]; ++k)
				suf[i][j + k] = add(suf[i][j + k], 1ll * suf[i + 1][j] * f[v][k] % Mod);

		sufsiz[i] = sufsiz[i + 1] + siz[v];
	}

	for (int i = 0; i < m; ++i) {
		int v = G.e[u][i];
		vector<int> h(siz[u]);

		for (int j = 0; j <= presiz[i]; ++j)
			for (int k = 0; k <= sufsiz[i + 1]; ++k)
				h[j + k] = add(h[j + k], 1ll * pre[i][j] * suf[i + 1][k] % Mod);

		for (int j = 1; j <= siz[v]; ++j)
			for (int k = 0; k <= presiz[i] + sufsiz[i + 1]; ++k) {
				ans = add(ans, 1ll * f[v][j] * h[k] % Mod * j % Mod * inv[j + k] % Mod * (siz[u] - siz[v] - 1) % Mod);
				f[u][j + 1] = add(f[u][j + 1], 1ll * f[v][j] * h[k] % Mod * j % Mod * inv[j + k] % Mod);
			}
	}
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	int testid, T;
	scanf("%d%d", &testid, &T);

	while (T--) {
		scanf("%d", &n), G.clear(n);

		for (int i = 1; i < n; ++i) {
			int u, v;
			scanf("%d%d", &u, &v);
			G.insert(u, v), G.insert(v, u);
		}

		inv[0] = inv[1] = 1;

		for (int i = 2; i <= n; ++i)
			inv[i] = 1ll * (Mod - Mod / i) * inv[Mod % i] % Mod;

		ans = 0, dfs(1, 0);
		printf("%d\n", ans);
	}

	return 0;
}