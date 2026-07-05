#include <bits/stdc++.h>
using namespace std;

const int N = 5005, mod = 998244353;
int g[N][N], f[N], dp[N][N], tmp[N], inv[N], dep[N], son[N], siz[N], ans;
vector<int> to[N];

inline void MOD(int &x) {
	if (x >= mod) x -= mod;
}

int qpow(int a, int b) {
	int r = 1;
	while (b) {
		if (b & 1) r = 1ll * r * a % mod;
		a = 1ll * a * a % mod;
		b >>= 1;
	}
	return r;
}

void dfs(int u, int fa) {
	dep[u] = 1, son[u] = 0, siz[u] = 1;
	for (int v : to[u]) {
		if (v == fa) continue;
		dfs(v, u);
		siz[u] += siz[v];
		if (dep[v] + 1 > dep[u]) {
			dep[u] = dep[v] + 1;
			son[u] = v;
		}
	}
	if (fa) ans += siz[u];
}

void dfs2(int u, int fa) {
	int V = 0;
	g[u][0] = 1;
	for (int v : to[u]) {
		if (v == fa || v == son[u]) continue;
		dfs2(v, u);
		for (int i = 0; i <= V + dep[v]; i ++ ) f[i] = 0;
		for (int i = 0; i <= V; i ++ )
			for (int j = 0; j <= dep[v]; j ++ ) {
				MOD(f[i + j] += 1ll * g[u][i] * dp[v][j] % mod);
			}
		V += dep[v];
		memcpy(g[u], f, sizeof f);
	}
	if (son[u]) {
		int v = son[u];
		dfs2(v, u);
		for (int i = 0; i <= V; i ++ )
			for (int j = 0; j <= dep[v]; j ++ ) {
				int p = 1ll * dp[v][j] * g[u][i] % mod * j % mod * inv[i + j] % mod;
				MOD(dp[u][j + 1] += p);
				MOD(ans += mod - 1ll * p * siz[v] % mod);
			}
		for (int i = 0; i <= V + dep[v]; i ++ ) f[i] = 0;
		for (int i = 0; i <= V; i ++ )
			for (int j = 0; j <= dep[v]; j ++ ) {
				MOD(f[i + j] += 1ll * g[u][i] * dp[v][j] % mod);
			}
		V += dep[v];
		memcpy(g[u], f, sizeof f);		
	}
	for (int v : to[u]) {
		if (v == fa || v == son[u]) continue;
		memcpy(tmp, g[u], sizeof g[u]);
		for (int i = 0; i <= V - dep[v]; i ++ ) f[i] = 0;
		int iv = qpow(dp[v][dep[v]], mod - 2);
		for (int i = V; i >= dep[v]; i -- ) {
			int k = 1ll * g[u][i] * iv % mod;
			f[i - dep[v]] = k;
			for (int j = 0; j <= dep[v]; j ++ ) {
				MOD(g[u][i - j] += mod - 1ll * k * dp[v][dep[v] - j] % mod);
			}
		}
		memcpy(g[u], tmp, sizeof tmp);
		for (int i = 0; i <= V - dep[v]; i ++ ) {
			for (int j = 0; j <= dep[v]; j ++ ) {
				int p = 1ll * dp[v][j] * f[i] % mod * j % mod * inv[i + j] % mod;
				MOD(dp[u][j + 1] += p);
				MOD(ans += mod - 1ll * p * siz[v] % mod);
			}
		}
	}
	if (to[u].size() == 1) {
		dp[u][1] = 1;
	}
//	cout << u << " : ";
//	for (int i = 0; i <= dep[u]; i ++ )
//		cout << dp[u][i] << ' ';
//	puts("");
}

void solve() {
	ans = 0;
	memset(dp, 0, sizeof dp);
	int n;
	scanf("%d", &n);
	for (int i = 1; i < n; i ++ ) {
		int a, b;
		scanf("%d%d", &a, &b);
		to[a].push_back(b);
		to[b].push_back(a);
	}
	dfs(1, 0);
	dfs2(1, 0);
	if (n == 1) puts("0");
	else printf("%d\n", ans);
	for (int i = 1; i <= n; i ++ ) to[i].clear();
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	for (int i = 1; i <= 5000; i ++ ) inv[i] = qpow(i, mod - 2);
	int c, t;
	scanf("%d%d", &c, &t);
	while (t -- ) {
		solve();
	}
	return 0;
}
/*
 * 
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7  
3 8
 * */
