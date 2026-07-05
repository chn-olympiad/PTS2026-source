#include <bits/stdc++.h>
#define int long long
#define mod 998244353
#define N 5010
using namespace std;

int c, t, n, u, v, ans, sum, f[N][N], g[N][N], h[N][N], gl[N], hl[N], gh[N], b[N], sz[N], l[N], inv[N];
// ans: 重边*sz的期望
vector<int> e[N];
int qpow (int a, int b = mod - 2, int m = mod) {
	a %= m;
	int ans = 1;
	while (b) {
		if (b % 2)
			(ans *= a) %= m;
		(a *= a) %= m;
		b /= 2;
	}
	return ans;
}
void dfs (int u, int fa) {
	sz[u] = l[u] = 1;
	for (int v : e[u])
		if (v != fa) {
			dfs (v, u);
			sz[u] += sz[v];
			l[u] = max (l[u], l[v] + 1);
		}
	if (u != 1)
		(sum += sz[u]) %= mod;
	int cnt = 0;
	for (int v : e[u])
		if (v != fa)
			b[++cnt] = v;
	if (cnt == 0) {
		f[u][1] = 1;
		return;
	}
	gl[0] = 0;
	for (int i = 1; i <= cnt; i++)
		gl[i] = gl[i - 1] + l[b[i]];
	hl[cnt + 1] = 0;
	for (int i = cnt; i >= 1; i--)
		hl[i] = hl[i + 1] + l[b[i]];
	for (int i = 1; i <= cnt; i++)
		for (int j = 0; j <= gl[cnt]; j++)
			g[i][j] = h[i][j] = 0;
	g[0][0] = 1;
	// gk, hk = sum{f1l1*f2l2*...*fnln}, l1+l2+...+ln = k
	// g = pre, h = suf
	for (int i = 1; i <= cnt; i++)
		for (int l1 = 0; l1 <= gl[i - 1]; l1++)
			for (int l2 = 0; l2 <= l[b[i]]; l2++)
				(g[i][l1 + l2] += g[i - 1][l1] * f[b[i]][l2]) %= mod;
	h[cnt + 1][0] = 1;
	for (int i = cnt; i >= 1; i--)
		for (int l1 = 0; l1 <= hl[i + 1]; l1++)
			for (int l2 = 0; l2 <= l[b[i]]; l2++)
				(h[i][l1 + l2] += h[i + 1][l1] * f[b[i]][l2]) %= mod;
	for (int i = 1; i <= cnt; i++) {
		for (int j = 0; j <= gl[cnt]; j++)
			gh[j] = 0;
		for (int k1 = 0; k1 <= gl[i - 1]; k1++)
			for (int k2 = 0; k2 <= hl[i + 1]; k2++)
				(gh[k1 + k2] += g[i - 1][k1] * h[i + 1][k2]) %= mod;
		int mx = gl[i - 1] + hl[i + 1];
		// rate = f[l] * l * sum{g[k1] * h[k2] / (l + k1 + k2)}
		for (int li = 0; li <= l[b[i]]; li++)
			for (int k = 0; k <= mx; k++) {
				int p = f[b[i]][li] * li % mod * gh[k] % mod * inv[li + k] % mod;
				(f[u][li + 1] += p) %= mod;
				(ans += p * sz[b[i]]) %= mod;
			}
	}
}
signed main() {
	freopen ("recollector.in", "r", stdin);
	freopen ("recollector.out", "w", stdout);
	for (int i = 1; i <= 5000; i++)
		inv[i] = qpow (i);
	scanf ("%lld%lld", &c, &t);
	while (t--) {
		scanf ("%lld", &n);
		if (n == 1) {
			printf ("0\n");
			continue;
		}
		for (int i = 1; i <= n; i++) {
			e[i].clear();
			for (int j = 0; j <= n; j++)
				f[i][j] = 0;
		}
		for (int i = 1; i < n; i++) {
			scanf ("%lld%lld", &u, &v);
			e[u].push_back (v);
			e[v].push_back (u);
		}
		sum = ans = 0;
		dfs (1, 0);
		printf ("%lld\n", (sum - ans + mod) % mod);
	}
	return 0;
}



