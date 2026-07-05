#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int N = 5005, mod = 998244353;

int c, t;
int n;
vector<int> tree[N];
int sz[N], mx[N], son[N];
int f[N][N], g[N][N], inv[N];

void dfs1(int u, int fa) {
	sz[u] = mx[u] = 1;
	for (int v : tree[u]) {
		if (v == fa) continue;
		dfs1(v, u);
		sz[u] += sz[v];
		mx[u] = max(mx[u], mx[v] + 1);
		if (mx[v] > mx[son[u]]) son[u] = v;
	}
}

int ksm(int a, int b) {
	int res = 1;
	for (; b; b >>= 1, a = (i64)a * a % mod)
		if (b & 1) res = (i64)res * a % mod;
	return res;
}

int sf[N], sg[N], tf[N], tg[N], nf[N], ng[N];
void dfs2(int u, int fa) {
	int ssz = 0;
	bool leaf = true;
	for (int v : tree[u]) {
		if (v == fa) continue;
		dfs2(v, u), ssz += sz[v], leaf = false;
	}
	
	memset(sf, 0, sizeof sf);
	memset(sg, 0, sizeof sg);
	memset(tf, 0, sizeof tf);
	memset(tg, 0, sizeof tg);
	sf[0] = 1;
	int sum = 0;
	for (int w : tree[u]) {
		if (w == fa) continue;
		for (int i = 0; i <= sum; i ++) tf[i] = tg[i] = 0;
		for (int i = 0; i <= sum; i ++)
			for (int j = 1; j <= mx[w]; j ++) {
				(tf[i + j] += (i64)sf[i] * f[w][j] % mod) %= mod;
				(tg[i + j] += ((i64)sg[i] * f[w][j] % mod + (i64)sf[i] * g[w][j] % mod) % mod) %= mod;
			}
		memcpy(sf, tf, sizeof tf);
		memcpy(sg, tg, sizeof tg);
		sum += mx[w];
	}
	for (int v : tree[u]) {
		if (v == fa || v == son[u]) continue;
		memcpy(tf, sf, sizeof sf);
		memcpy(tg, sg, sizeof sg);
		// ÍË±³°ü
		int pos = 1;
		while (!f[v][pos]) pos ++;
		int invf = ksm(f[v][pos], mod - 2);
		for (int i = 1; i <= sum; i ++)
			if (tf[i]) {
				assert(i >= pos);
				tf[i - pos] = (i64)tf[i] * invf % mod;
				for (int j = pos; j <= mx[v]; j ++)
					(tf[i - pos + j] -= (i64)tf[i - pos] * f[v][j] % mod) %= mod;
			}
		for (int i = 0; i <= sum; i ++)
			for (int j = 1; j <= mx[v] && i + j <= sum; j ++)
				(tg[i + j] -= (i64)tf[i] * g[v][j] % mod) %= mod;
		for (int i = 1; i <= sum; i ++)
			if (tg[i]) {
				assert(i >= pos);
				tg[i - pos] = (i64)tg[i] * invf % mod;
				for (int j = pos; j <= mx[v]; j ++)
					(tg[i - pos + j] -= (i64)tg[i - pos] * f[v][j] % mod) %= mod;
			}
		memset(nf, 0, sizeof nf);
		memset(ng, 0, sizeof ng);
		for (int i = 1; i <= mx[v]; i ++) {
			for (int j = 0; j <= sum; j ++) nf[j] = ng[j] = 0;
			for (int j = 0; j <= sum - i; j ++) {
				nf[i + j] = (i64)tf[j] * f[v][i] % mod;
				ng[i + j] = ((i64)tg[j] * f[v][i] % mod + (i64)tf[j] * g[v][i] % mod) % mod;
			}
			for (int j = i; j <= sum; j ++) {
				int pr = (i64)i * inv[j] % mod;
				(f[u][i + 1] += (i64)nf[j] * pr % mod) %= mod;
				(g[u][i + 1] += ((i64)ng[j] * pr % mod + (i64)(ssz - sz[v]) * nf[j] % mod * pr % mod) % mod) %= mod;
			}
		}
	}
	if (leaf) f[u][1] = 1;
	else {
		for (int i = 0; i <= sz[u]; i ++) sf[i] = tf[i] = sg[i] = tg[i] = 0;
		sum = 0, sf[0] = 1;
		for (int w : tree[u]) {
			if (w == fa || w == son[u]) continue;
			for (int i = 0; i <= sum; i ++) tf[i] = tg[i] = 0;
			for (int i = 0; i <= sum; i ++)
				for (int j = 1; j <= mx[w]; j ++) {
					(tf[i + j] += (i64)sf[i] * f[w][j] % mod) %= mod;
					(tg[i + j] += ((i64)sg[i] * f[w][j] % mod + (i64)sf[i] * g[w][j] % mod) % mod) %= mod;
				}
			memcpy(sf, tf, sizeof tf);
			memcpy(sg, tg, sizeof tg);
			sum += mx[w];
		}
		for (int i = 1; i <= mx[son[u]]; i ++) {
			for (int j = i; j <= sum + i; j ++) tf[j] = tg[j] = 0;
			for (int j = 0; j <= sum; j ++) {
				tf[i + j] = (i64)sf[j] * f[son[u]][i] % mod;
				tg[i + j] = ((i64)sg[j] * f[son[u]][i] % mod + (i64)sf[j] * g[son[u]][i] % mod) % mod;
			}
			for (int j = i; j <= sum + i; j ++) {
				int pr = (i64)i * inv[j] % mod;
				(f[u][i + 1] += (i64)tf[j] * pr % mod) %= mod;
				(g[u][i + 1] += ((i64)tg[j] * pr % mod + (i64)(ssz - sz[son[u]]) * tf[j] % mod * pr % mod) % mod) %= mod;
			}
		}
	}
}

void solve() {
	cin >> n;
	
	memset(son, 0, sizeof son);
	for (int i = 1; i <= n; i ++) {
		tree[i].clear();
		memset(f[i], 0, sizeof f[i]);
		memset(g[i], 0, sizeof g[i]);
	}
	
	for (int i = 1; i < n; i ++) {
		int u, v;
		cin >> u >> v;
		tree[u].push_back(v);
		tree[v].push_back(u); 
	}
	
	dfs1(1, -1), dfs2(1, -1);
	
	int res = 0;
	for (int i = 1; i <= n; i ++)
		(res += g[1][i]) %= mod;
	cout << (res + mod) % mod << '\n';
}

int main() {
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(0);
	
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	
	inv[1] = 1;
	for (int i = 2; i <= 5000; i ++)
		inv[i] = mod - (i64)mod / i * inv[mod % i] % mod;

	cin >> c >> t;
	
	while (t -- ) solve();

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
