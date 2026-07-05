#include <bits/stdc++.h>
#define INF 0x3f3f3f3f
#define INF_LL 0x3f3f3f3f3f3f3f3f
using namespace std;

using ll = long long;
using ull = unsigned long long;

const int N = 5000 + 5, P = 998244353, V = 5000;

void reduce(int &x) {
	if (x >= P) {
		x -= P;
	}
}
void reduce(int &x, ll y) {
	x = (x + y) % P;
}

int qpow(int a, int b) {
	int res = 1;
	while (b) {
		if (b & 1) {
			res = 1ll * res * a % P;
		}
		a = 1ll * a * a % P;
		b >>= 1;
	}
	return res;
}

int inv[N];

int n;

int nxt[N << 1], to[N << 1], hd[N], edc;

void adde(int x, int y) {
	++edc;
	nxt[edc] = hd[x];
	to[edc] = y;
	hd[x] = edc;
}

int f[N][N], sz[N];

int vt[N], len;

int pre[N][N], suf[N][N];

int tmp[N], res;

void dfs(int u, int fa) {
	sz[u] = 1;
	for (int i = hd[u]; i; i = nxt[i]) {
		int v = to[i];
		if (v == fa) {
			continue;
		}
		dfs(v, u);
		sz[u] += sz[v];
	}
	len = 0;
	for (int i = hd[u]; i; i = nxt[i]) {
		int v = to[i];
		if (v == fa) {
			continue;
		}
		vt[++len] = v;
	}
	if (len == 0) {
		f[u][1] = 1;
		return ;
	}
	memset(f[u], 0, sizeof(int) * (sz[u] + 1));
	pre[0][0] = suf[len + 1][0] = 1;
	for (int i = 1, cur = 0; i <= len; ++i) {
		int v = vt[i];
		for (int j = 0; j <= sz[v]; ++j) {
			for (int k = 0; k <= cur; ++k) {
				reduce(pre[i][j + k], 1ll * f[v][j] * pre[i - 1][k]);
			}
		}
		cur += sz[v];
		// cout << u << ' ' << v << ' ' << f[v][2] << ' ' << pre[i][1] << '\n';
	}
	for (int i = len, cur = 0; i >= 0; --i) {
		int v = vt[i];
		for (int j = 0; j <= sz[v]; ++j) {
			for (int k = 0; k <= cur; ++k) {
				reduce(suf[i][j + k], 1ll * f[v][j] * suf[i + 1][k]);
			}
		}
		cur += sz[v];
		// cout << v << ' ' << f[v][1] << '\n';
	}
	for (int i = 1; i <= len; ++i) {
		int v = vt[i];
		for (int j = 0; j <= sz[u]; ++j) {
			tmp[j] = 0;
		}
		for (int j = 0; j <= sz[u]; ++j) {
			for (int k = 0; k <= sz[u] - j; ++k) {
				// cout << u << ' ' << v << ' ' << j << ' ' << k << ' ' << pre[i - 1][j] << ' ' << suf[i + 1][k] << '\n';
				reduce(tmp[j + k], 1ll * pre[i - 1][j] * suf[i + 1][k]);
			}
		}
		for (int j = 1; j <= sz[v]; ++j) {
			for (int k = 0; k <= sz[u] - sz[v]; ++k) {
				reduce(f[u][j + 1], 1ll * f[v][j] * tmp[k] % P * j % P * inv[j + k]);
				reduce(res, 1ll * f[v][j] * tmp[k] % P * k % P * inv[j + k] % P * sz[v]);
				// cout << u << ' ' << v << ' ' << j << ' ' << 1ll * f[v][j] << ' ' <<  tmp[k] % P << ' ' << 1ll * k % P * inv[j + k] % P << '\n';
			}
		}
		// for (int i = 1; i <= sz[u]; ++i) {
		// 	cout << u << ' ' << v << ' ' << i << ' ' << tmp[i] << '\n';
		// }
	}
	// for (int i = 1; i <= sz[u]; ++i) {
	// 	cout << u << ' ' << i << ' ' << f[u][i] << '\n';
	// }
	for (int i = 0; i <= len + 1; ++i) {
		memset(pre[i], 0, sizeof(int) * (sz[u] + 1));
		memset(suf[i], 0, sizeof(int) * (sz[u] + 1));
	}
	// cout << u << ' ' << res << '\n';
}

void solve() {
	cin >> n;
	memset(hd + 1, 0, sizeof(int) * n);
	edc = res = 0;
	for (int i = 1, x, y; i < n; ++i) {
		cin >> x >> y;
		adde(x, y);
		adde(y, x);
	}
	dfs(1, 0);
	cout << res << '\n';
}

int main() {
	assert(freopen("recollector.in", "r", stdin));
	assert(freopen("recollector.out", "w", stdout));
	
	cin.tie(0), cout.tie(0);
	ios::sync_with_stdio(0);

	int c, T;
	cin >> c >> T;
	for (int i = 1; i <= V; ++i) {
		inv[i] = qpow(i, P - 2);
	}
	while (T--) {
		solve();
	}

	return 0;
}