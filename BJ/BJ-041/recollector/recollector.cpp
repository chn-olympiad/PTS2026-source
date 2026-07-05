#include <bits/stdc++.h>
using namespace std;
const int MAXN = 5000, MOD = 998244353;
int C, T, n;
int fac[MAXN + 5], invfac[MAXN + 5], invn[MAXN + 5];
int sz[MAXN + 5], len[MAXN + 5], f[MAXN + 5][MAXN + 5], g[MAXN + 5][MAXN + 5], tp[MAXN + 5];
int mnl[MAXN + 5], invfmnl[MAXN + 5], ans;
vector<int> G[MAXN + 5];
inline void addm(int &x, int d) {
	x = (0LL + x + d + MOD) % MOD;
}
inline int qpow(int a, int b) {
	int res = 1;
	while (b) {
		if (b & 1) res = 1LL * res * a % MOD;
		a = 1LL * a * a % MOD;
		b >>= 1;
	}
	return res;
}
inline int inv(int a) {
	return qpow(a, MOD - 2);
}
void dfs(int u, int fa) {
	sz[u] = len[u] = 1;
	g[u][0] = 1;
	int sm = 0;
	for (int i = 0; i < (int) G[u].size(); i ++) {
		int v = G[u][i];
		if (v == fa) continue;
		dfs(v, u);
		memset(tp, 0, sizeof(tp));
		for (int j = 0; j <= sm; j ++) {
			for (int k = mnl[v]; k <= len[v]; k ++) {
				addm(tp[j + k], 1LL * g[u][j] * f[v][k] % MOD);
			}
		}
		memcpy(g[u], tp, sizeof(tp));
		sm += len[v];
		//printf("g %d  ", u);
		//for (int j = 0; j <= sm; j ++) printf("%d ", g[u][j]);
		//putchar('\n');
		//for (int j = sm; j >= 0; j --) {
			//g[u][j] = 0;
			//for (int k = mnl[v]; k <= len[v] && k <= j; k ++) {
				//addm(g[u][j], 1LL * g[u][j - k] * f[v][k] % MOD);
				////printf(" %d %d  %d %d\n", j, k, g[u][j - k], f[v][k]);
			//}
		//}
		sz[u] += sz[v];
		len[u] = max(len[u], len[v] + 1);
	}
	//printf("g %d  ", u);
	//for (int i = 0; i <= sm; i ++) printf("%d ", g[u][i]);
	//putchar('\n');
	for (int i = 0; i < (int) G[u].size(); i ++) {
		int v = G[u][i];
		if (v == fa) continue;
		sm -= len[v];
		for (int j = 0; j <= sm; j ++) {
			tp[j] = g[u][j + mnl[v]];
			for (int k = mnl[v] + 1; k <= len[v] && k <= j + mnl[v]; k ++)
				addm(tp[j], -1LL * tp[j + mnl[v] - k] * f[v][k] % MOD);
			tp[j] = 1LL * tp[j] * invfmnl[v] % MOD;
		}
		//printf("tp ");
		//for (int j = 0; j <= sm; j ++) printf("%d ", tp[j]);
		//putchar('\n');
		for (int j = 0; j <= sm; j ++) {
			for (int k = mnl[v]; k <= len[v]; k ++) {
				int p = 1LL * tp[j] * f[v][k] % MOD * k % MOD * invn[j + k] % MOD;
				//printf("%d %d %d  %d %d %d %d\n", j, k, p, tp[j], f[v][k], k, invn[j + k]);
				addm(f[u][k + 1], p);
				addm(ans, -1LL * p * sz[v] % MOD);
			}
		}
		sm += len[v];
	}
	mnl[u] = 0;
	for (int i = 1; i <= len[u]; i ++) {
		if (f[u][i]) {
			mnl[u] = i;
			break;
		}
	}
	if (! mnl[u]) {
		f[u][1] = 1;
		mnl[u] = 1;
	}
	//printf("f %d  ", u);
	//for (int i = 1; i <= len[u]; i ++) printf("%d ", f[u][i]);
	//putchar('\n');
	invfmnl[u] = inv(f[u][mnl[u]]);
}
int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	scanf("%d%d", &C, &T);
	fac[0] = 1;
	for (int i = 1; i <= MAXN; i ++) fac[i] = 1LL * fac[i - 1] * i % MOD;
	invfac[MAXN] = inv(fac[MAXN]);
	for (int i = MAXN - 1; i >= 0; i --) invfac[i] = 1LL * invfac[i + 1] * (i + 1) % MOD;
	for (int i = 1; i <= MAXN; i ++) invn[i] = 1LL * invfac[i] * fac[i - 1] % MOD;
	while (T --) {
		scanf("%d", &n);
		for (int i = 1; i <= n; i ++) G[i].clear();
		for (int i = 1; i < n; i ++) {
			int u, v;
			scanf("%d%d", &u, &v);
			G[u].push_back(v);
			G[v].push_back(u);
		}
		ans = 0;
		memset(f, 0, sizeof(f));
		memset(g, 0, sizeof(g));
		dfs(1, 0);
		for (int i = 2; i <= n; i ++) addm(ans, sz[i]);
		printf("%d\n", ans);
	}
	return 0;
}
