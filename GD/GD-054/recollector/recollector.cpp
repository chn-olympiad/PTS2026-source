#include <bits/stdc++.h>
#define il inline 
using namespace std;
const int N = 5005, p = 998244353;
il int qpow(int a, int b = p - 2) {
	int res = 1;
	for (; b; b >>= 1, a = 1ll * a * a % p) if (b & 1) res = 1ll * res * a % p;
	return res;
}
il void add(int& x, int v) {
	x = (x + v >= p ? x + v - p : x + v);
}
int inv[N];
il void prework(int n = 5000) {
	for (int i = 1; i <= n; i++) inv[i] = qpow(i); 
}
int cas, twt, n, u, v, siz[N], f[N][N], son[N], tot, pre[N][N], suf[N][N], dp[N], szp[N], szs[N], ans, len[N];
vector<int> g[N];
il void dfs(int u = 1, int fat = 0) {
	siz[u] = len[u] = 1;
	for (int v : g[u]) if (v != fat) dfs(v, u), siz[u] += siz[v], len[u] = max(len[u], len[v] + 1);
	tot = 0;
	for (int v : g[u]) if (v != fat) son[++tot] = v;
	for (int i = 0; i <= len[u]; i++) pre[0][i] = suf[tot + 1][i] = f[u][i] = 0;
	szp[0] = pre[0][0] = 1;
	for (int d = 1; d <= tot; d++) {
		int v = son[d];
		szp[d] = szp[d - 1] + len[v];
		for (int i = 0; i <= szp[d]; i++) pre[d][i] = 0;
		for (int i = 0; i <= szp[d - 1]; i++) {
			for (int j = 0; j <= len[v]; j++) {
				add(pre[d][i + j], 1ll * pre[d - 1][i] * f[v][j] % p);
			}
		}
	}
	szs[tot + 1] = suf[tot + 1][0] = 1;
	for (int d = tot; d >= 1; d--) {
		int v = son[d];
		szs[d] = szs[d + 1] + len[v];
		for (int i = 0; i <= szs[d]; i++) suf[d][i] = 0;
		for (int i = 0; i <= szs[d + 1]; i++) {
			for (int j = 0; j <= len[v]; j++) {
				add(suf[d][i + j], 1ll * suf[d + 1][i] * f[v][j] % p);
			}
		}
	} 
	for (int d = 1; d <= tot; d++) {
		int v = son[d];
		for (int i = 0; i <= szp[d - 1] + szs[d + 1]; i++) dp[i] = 0;
		for (int i = 0; i <= szp[d - 1]; i++) {
			for (int j = 0; j <= szs[d + 1]; j++) {
				add(dp[i + j], 1ll * pre[d - 1][i] * suf[d + 1][j] % p);
			}
		}
		int res = 0;
		for (int i = 1; i <= len[v]; i++) {
			for (int j = 0; j <= szp[d - 1] + szs[d + 1]; j++) {
				int val = 1ll * inv[i + j] * f[v][i] % p * dp[j] % p;
				add(res, 1ll * j * val % p);
				add(f[u][i + 1], 1ll * i * val % p);
			}
		}
		add(ans, 1ll * res * siz[v] % p);
		
	}
	if (tot == 0) f[u][1] = 1;
}
il void clear() {
	for (int i = 1; i <= n; i++) g[i].clear();
}
il void solve() {
	cin >> n;
	clear();
	for (int i = 1; i < n; i++) {
		cin >> u >> v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	ans = 0;
	dfs();
	cout << ans << '\n';
}
signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	prework();
	cin >> cas >> twt;
	while (twt--) solve();
}
