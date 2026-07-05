#include <bits/stdc++.h>
using namespace std;

const int N = 5000;
const unsigned long long mod = 998244353LL;

int n;
vector<int> e[N + 10], son;
int sz[N + 10], len[N + 10];
unsigned long long inv[N + 10]; int ma;
unsigned long long F[N + 10][N + 10], G[N + 10][N + 10];
//long long f[N + 10], g[N + 10];
unsigned long long nxt_f[N + 10], nxt_g[N + 10];
unsigned long long f[20][N + 10], g[20][N + 10];

unsigned long long q_pow(unsigned long long u, unsigned long long v) {
	unsigned long long res = 1LL;
	while (v) {
		if (v & 1LL) res = res * u % mod;
		u = u * u % mod, v >>= 1;
	}
	return res;
}

void init() {
	memset(F, 0, sizeof(F)); memset(G, 0, sizeof(G));
//	memset(f, 0, sizeof(f)); memset(g, 0, sizeof(g));
	memset(nxt_f, 0, sizeof(nxt_f)); memset(nxt_g, 0, sizeof(nxt_g));
	memset(sz, 0, sizeof(sz)); memset(len, 0, sizeof(len));
	for (int i = 0; i <= N + 5; ++i) e[i].clear();
} 

inline void add(unsigned long long &u, unsigned long long v) {
	u = (u + v) % mod;
}

bool cmp(int u, int v) {
	return len[u] > len[v]; 
}

void solve(int p, int s, int t, int sum, int u) {
	// cout << p << ' ' << s << ' ' << t << ' ' << sum << ' ' << u << '\n';
	if (s == t) {
		int x = son[s]; ma = max(ma, len[x]);
		for (int i = 0; i <= sum; ++i) {
			for (int j = 1; j <= len[x]; ++j) {
				unsigned long long bruh = f[p][i] * F[x][j] % mod, INV = (unsigned long long)j * inv[i + j] % mod;
				add(F[u][j + 1], bruh * INV);
				add(G[u][j + 1], (g[p][i] * F[x][j] + G[x][j] * f[p][i] + (unsigned long long)(sz[u] - sz[x] - 1LL) * bruh)
					% mod * INV);
			}
		}
		return;
	}
	int mid = (s + t) >> 1, tmp = 0LL, q = p; ++p;
	f[p][0] = 1LL, g[p][0] = 0LL;
	for (int idx = mid + 1; idx <= t; ++idx) {
		int x = son[idx];
		for (int i = 0; i <= tmp + len[x]; ++i) nxt_f[i] = nxt_g[i] = 0LL;
		for (int i = 0; i <= tmp; ++i) {
			for (int j = 1; j <= len[x]; ++j) {
				add(nxt_f[i + j], f[p][i] * F[x][j]);
				add(nxt_g[i + j], g[p][i] * F[x][j] + G[x][j] * f[p][i]);
			}
		}
		tmp += len[x];
		for (int i = 0; i <= tmp; ++i) f[p][i] = nxt_f[i], g[p][i] = nxt_g[i]; 
	}
	for (int i = 0; i <= tmp + sum; ++i) nxt_f[i] = nxt_g[i] = 0LL;
	for (int i = 0; i <= tmp; ++i) {
		for (int j = 1; j <= sum; ++j) {
			add(nxt_f[i + j], f[p][i] * f[q][j]);
			add(nxt_g[i + j], g[p][i] * f[q][j] + g[q][j] * f[p][i]);
		}
	}
	for (int i = 0; i <= tmp + sum; ++i) f[p][i] = nxt_f[i], g[p][i] = nxt_g[i]; 
	solve(p, s, mid, tmp + sum, u); tmp = 0LL;
	f[p][0] = 1LL, g[p][0] = 0LL;
	for (int idx = s; idx <= mid; ++idx) {
		int x = son[idx];
		for (int i = 0; i <= tmp + len[x]; ++i) nxt_f[i] = nxt_g[i] = 0LL;
		for (int i = 0; i <= tmp; ++i) {
			for (int j = 1; j <= len[x]; ++j) {
				add(nxt_f[i + j], f[p][i] * F[x][j]);
				add(nxt_g[i + j], g[p][i] * F[x][j] + G[x][j] * f[p][i]);
			}
		}
		tmp += len[x];
		for (int i = 0; i <= tmp; ++i) f[p][i] = nxt_f[i], g[p][i] = nxt_g[i]; 
	}
	for (int i = 0; i <= tmp + sum; ++i) nxt_f[i] = nxt_g[i] = 0LL;
	for (int i = 0; i <= tmp; ++i) {
		for (int j = 1; j <= sum; ++j) {
			add(nxt_f[i + j], f[p][i] * f[q][j]);
			add(nxt_g[i + j], g[p][i] * f[q][j] + g[q][j] * f[p][i]);
		}
	}
	for (int i = 0; i <= tmp + sum; ++i) f[p][i] = nxt_f[i], g[p][i] = nxt_g[i]; 
	solve(p, mid + 1, t, tmp + sum, u);
}

void dfs(int l, int u) {
	sz[u] = 1;
	for (int v : e[u]) {
		if (v == l) continue;
		dfs(u, v); sz[u] += sz[v];
	}
	son.clear();
	for (int v : e[u]) {
		if (v != l) son.push_back(v);
	}
	if (son.empty()) {
		F[u][1] = 1LL, len[u] = 1; return;
	}
	sort(son.begin(), son.end(), cmp);
	memset(f[0], 0, sizeof(f[0])); memset(g[0], 0, sizeof(g[0]));
	f[0][0] = 1LL, ma = len[son[0]]; int tmp = 0;
	for (int idx = 1; idx < (int)son.size(); ++idx) {
		int x = son[idx];
		for (int i = 0; i <= tmp + len[x]; ++i) nxt_f[i] = nxt_g[i] = 0LL;
		for (int i = 0; i <= tmp; ++i) {
			for (int j = 1; j <= len[x]; ++j) {
				add(nxt_f[i + j], f[0][i] * F[x][j]);
				add(nxt_g[i + j], g[0][i] * F[x][j] + G[x][j] * f[0][i]);
			}
		}
		tmp += len[x];
		for (int i = 0; i <= tmp; ++i) f[0][i] = nxt_f[i], g[0][i] = nxt_g[i]; 
	}
	int x = son[0];
	for (int i = 0; i <= tmp; ++i) {
		for (int j = 1; j <= len[x]; ++j) {
			unsigned long long bruh = f[0][i] * F[x][j] % mod, INV = (unsigned long long)j * inv[i + j] % mod;
			add(F[u][j + 1], bruh * INV);
			add(G[u][j + 1], (g[0][i] * F[x][j] + G[x][j] * f[0][i] + (unsigned long long)(sz[u] - sz[x] - 1LL) * bruh)
				% mod * INV);
		}
	}
	if ((int)son.size() == 1) {
		len[u] = ma + 1; return;
	}
	memset(f[0], 0, sizeof(f[0])); memset(g[0], 0, sizeof(g[0]));
	for (int i = 1; i <= len[x]; ++i) f[0][i] = F[x][i], g[0][i] = G[x][i];
	solve(0, 1, (int)son.size() - 1, len[x], u);
	len[u] = ma + 1;
}

void work() {
	cin >> n; init();
	for (int i = 1; i < n; ++i) {
		int u, v; cin >> u >> v;
		e[u].push_back(v); e[v].push_back(u);
	}
	dfs(0, 1); unsigned long long ans = 0LL;
	for (int i = 1; i <= n; ++i) ans = (ans + G[1][i]) % mod;
	cout << ans << '\n';
}

int main() {
	freopen("recollector.in", "r", stdin); freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	inv[0] = 1LL;
	for (int i = 1; i <= N + 5; ++i) inv[i] = q_pow((long long)i, mod - 2LL);
	int _c, T; cin >> _c >> T;
	while (T--) work();
	return 0;
}

/*
0 1
5
1 2
1 3
2 4
2 5
*/
