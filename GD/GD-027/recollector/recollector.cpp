#include <bits/stdc++.h>
using namespace std;
typedef long long LL;
const int mod = 998244353;
void Fplus(LL &x, LL y) { if ((x += y) >= mod) x -= mod; }
void Fminus(LL &x, LL y) { x = (x < y ? x + mod - y : x - y); }

int c, T, n, sz[5005], ht[5005];
LL f[5005][5005], tf[5005], tg[5005], th[5005], ans, inv[5005];
vector<int> g[5005];

LL qpow(LL x, LL cnt) {
	LL ret = 1;
	for (; cnt; cnt >>= 1, x = x * x % mod) if (cnt & 1) ret = ret * x % mod;
	return ret;
}

void dfs(int u, int fa) {
	sz[u] = ht[u] = 1;
	for (int v : g[u]) if (v != fa) dfs(v, u), ht[u] = max(ht[u], ht[v] + 1), sz[u] += sz[v];
	int sm = 0; memset(tf, 0, sizeof tf), tf[0] = 1;
	for (int v : g[u]) if (v != fa) {
		memcpy(tg, tf, sizeof tf), memset(tf, 0, sizeof tf);
		for (int i = 0; i <= sm; i++) for (int j = 1; j <= ht[v]; j++) Fplus(tf[i + j], tg[i] * f[v][j] % mod);
		sm += ht[v];
	}
	memset(f[u], 0, sizeof f[u]);
	for (int v : g[u]) if (v != fa) {
		int cur = 0; while (cur <= ht[v] && !f[v][cur]) cur++;
		LL p = qpow(f[v][cur], mod - 2);
		memcpy(tg, tf, sizeof tf), memcpy(th, tf, sizeof tf), memset(tf, 0, sizeof tf);
		for (int i = 0; i <= sm - ht[v]; i++) {
			tf[i] = tg[i + cur] * p % mod;
			for (int j = 1; j <= ht[v]; j++) Fminus(tg[i + j], tf[i] * f[v][j] % mod);
		}
		for (int i = 1; i <= ht[v]; i++) for (int j = 0; j <= sm - ht[v]; j++) {
			LL tmp = f[v][i] * tf[j] % mod * (i * inv[i + j] % mod) % mod;
			Fplus(f[u][i + 1], tmp), Fminus(ans, tmp * sz[v] % mod);
		}
		memcpy(tf, th, sizeof tf);
	}
	if (g[u].size() == 1 && u != 1) f[u][1] = 1;
	if (u != 1) Fplus(ans, sz[u]);
}

void work() {
	scanf("%d", &n), ans = 0;
	for (int i = 1, x, y; i < n; i++) scanf("%d %d", &x, &y), g[x].push_back(y), g[y].push_back(x);
	dfs(1, 0), printf("%lld\n", ans);
	for (int i = 1; i <= n; i++) g[i].clear();
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	scanf("%d %d", &c, &T);
	inv[1] = 1; for (int i = 2; i <= 5000; i++) inv[i] = inv[mod % i] * (mod - mod / i) % mod;
	while (T--) work();
	return 0;
}
