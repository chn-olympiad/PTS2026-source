#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 5010, mod = 998244353;
int n, id, T, f[N], g[N][N], p[N], deg[N], ans;
// f[i]：i 所在重链长度的期望
// g[i,j]：(i,j) 是重边的概率 
int head[N], nxt[N << 1], to[N << 1], idx;
int qpow (int a, int b = mod - 2) {
	int res = 1;
	for (; b; b >>= 1, a = a * a % mod)
		if (b & 1)
			res = res * a % mod;
	return res;
}
void add (int u, int v) {
	to[++idx] = v, nxt[idx] = head[u], head[u] = idx;
	to[++idx] = u, nxt[idx] = head[v], head[v] = idx;
}
void dfs (int u, int fa) {
	int sum = 0;
	p[u] = fa;
	for (int i = head[u]; i; i = nxt[i]) {
		int v = to[i];
		if (v != fa)
			dfs(v, u), sum = (sum + f[v]) % mod;
	}
	int inv = qpow(sum);
	for (int i = head[u]; i; i = nxt[i]) {
		int v = to[i];
		if (v == fa)
			continue;
		g[u][v] = f[v] * inv % mod;
		f[u] = (f[u] + (f[v] + 1) * g[u][v] % mod) % mod;
	}
}
void solve () {
	cin >> n, idx = 0;
	memset(head, 0, sizeof(head));
	for (int i = 1; i <= n; ++i)
		deg[i] = f[i] = 0;
	for (int i = 1, u, v; i < n; ++i) {
		cin >> u >> v, add(u, v);
		++deg[u], ++deg[v];
	}
	for (int i = 2; i <= n; ++i)
		if (deg[i] == 1)
			f[i] = 1;
	dfs(1, 0), ans = 0;
	for (int i = 1; i <= n; ++i) {
		int u = i, res = 0;
		while (u != 1)
			res = (res + (1 - g[p[u]][u] + mod) % mod) % mod, u = p[u];
		ans = (ans + res) % mod;
	}
	cout << ans << endl;
}
signed main () {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	cin >> id >> T;
	while (T--)
		solve();
	return 0;
}
