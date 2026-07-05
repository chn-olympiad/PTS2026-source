#include <bits/stdc++.h>
using namespace std;

long long read() {
	long long x = 0, k = 1; char c = getchar();
	while (c != '-' && (c < '0' || c > '9')) c = getchar();
	if (c == '-') k = -1, c = getchar();
	while (c >= '0' && c <= '9') x = (x << 1) + (x << 3) + (c ^ 48), c = getchar();
	return x * k;
}

const int N = 5007;
const long long mod = 998244353;

int n;
vector<pair<int, int> > to[N];
long long f[N][N], g[N], e[N], ans[N];
long long fac[N], ifac[N], inv[N];
int siz[N], ht[N], hsum[N];

long long ksm(long long x, long long y = mod - 2) {
	long long res = 1;
	for (; y; y >>= 1, (x *= x) %= mod)
		if (y & 1) (res *= x) %= mod;
	return res;
}

void dfs(int u, int fa) {
	for (int i = 0; i <= n + 1; i ++)
		f[u][i] = 0;
	siz[u] = 1, ht[u] = 1, hsum[u] = 0;
	int wjc = 0;
	for (auto v : to[u]) {
		if (v.first == fa) continue;
		dfs(v.first, u); wjc ++;
	}
	for (int i = 0; i <= n + 1; i ++)
		g[i] = 0;
	g[0] = 1;
	for (auto v : to[u]) {
		if (v.first == fa) continue;
		for (int s = hsum[u]; s >= 0; s --) {
			for (int j = 1; j <= ht[v.first]; j ++)
				(g[s + j] += g[s] * f[v.first][j] % mod) %= mod;
			g[s] = 0;
		}
		siz[u] += siz[v.first];
		hsum[u] += ht[v.first];
		ht[u] = max(ht[u], ht[v.first] + 1);
	}
	for (auto v : to[u]) {
		if (v.first == fa) continue;
		int low = -1;
		for (; low <= ht[v.first]; low ++)
			if (f[v.first][low] > 0) break;
		long long temp = ksm(f[v.first][low]);
		for (int s = low; s <= hsum[u] - ht[v.first] + low; s ++) {
			for (int j = low + 1; j <= s && j <= ht[v.first]; j ++)
				g[s] = (g[s] - g[s - j] * f[v.first][j] % mod + mod) % mod;
			g[s - low] = g[s] * temp % mod; g[s] = 0;
		}
		for (int s = hsum[u] - ht[v.first] + 1; s <= hsum[u]; s ++)
			g[s] = 0;
		for (int l = 1; l <= ht[v.first]; l ++) {
			for (int s = 0; s <= hsum[u] - ht[v.first]; s ++) {
				long long ret = l * f[v.first][l] % mod * g[s] % mod * inv[s + l] % mod;
				(f[u][l + 1] += ret) %= mod;
				(e[v.second] += ret) %= mod;
			}
		}
		for (int s = hsum[u] - ht[v.first]; s >= 0; s --) {
			for (int j = 1; j <= ht[v.first]; j ++)
				(g[s + j] += g[s] * f[v.first][j] % mod) %= mod;
			g[s] = 0;
		}
	}
	if (wjc == 0)
		f[u][1] = 1;
}

void dfs2(int u, int fa, long long ret) {
	ans[u] = ret;
	for (auto v : to[u]) {
		if (v.first == fa) continue;
		dfs2(v.first, u, (ret - e[v.second] + 1 + mod) % mod);
	}
}

void solve() {
	n = read();
	fac[0] = 1; for (int i = 1; i <= n; i ++) fac[i] = fac[i - 1] * i % mod;
	ifac[n] = ksm(fac[n]); for (int i = n - 1; i >= 0; i --) ifac[i] = ifac[i + 1] * (i + 1) % mod;
	for (int i = 1; i <= n; i ++) inv[i] = ifac[i] * fac[i - 1] % mod;
	for (int i = 1; i <= n; i ++)
		to[i].clear();
	for (int i = 1, u, v; i < n; i ++) {
		u = read(), v = read();
		to[u].push_back({v, i});
		to[v].push_back({u, i});
		e[i] = 0;
	}
	dfs(1, 0);
	dfs2(1, 0, 0);
	long long res = 0;
	for (int i = 1; i <= n; i ++)
		(res += ans[i]) %= mod;
	cout << res << '\n';
}

signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	int c, t = 1;
	c = read(), t = read();
	while (t --)
		solve();
	return 0;
}
/*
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

*/
