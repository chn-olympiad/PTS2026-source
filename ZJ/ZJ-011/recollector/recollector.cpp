#include <bits/stdc++.h>
#define INF 0x3f3f3f3f
#define INF_LL 0x3f3f3f3f3f3f3f3f
using namespace std;

using ll = long long;
using ull = unsigned long long;

const int N = 5000 + 5, P = 998244353, V = 5000, g = 3, ivg = (P + 1) / g;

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

int pos[N << 2], fl;
ull pw[N << 2];
void initpos(int n) {
	fl = 1;
	while (fl <= n) {
		fl <<= 1;
	}
	for (int i = 1; i < fl; ++i) {
		pos[i] = (pos[i >> 1] >> 1) | (i & 1 ? (fl >> 1) : 0);
	}
}
void NTT(ull *f, int op) {
	for (int i = 1; i < fl; ++i) {
		if (pos[i] < i) {
			swap(f[i], f[pos[i]]);
		}
	}
	for (int l = 1; l < fl; l <<= 1) {
		int w = qpow((op == 1 ? g : ivg), (P - 1) / (l << 1));
		pw[0] = 1;
		for (int i = 1; i < l; ++i) {
			pw[i] = 1ll * pw[i - 1] * w % P;
		}
		for (int s = 0; s < fl; s += (l << 1)) {
			for (int i = s; i < s + l; ++i) {
				ull tmp = f[i + l] * pw[i - s] % P;
				f[i + l] = f[i] - tmp + P;
				f[i] += tmp;
			}
		}
		if (l == (1 << 15)) {
			for (int i = 0; i < fl; ++i) {
				f[i] %= P;
			}
		}
	}
	if (op == 1) {
		for (int i = 0; i < fl; ++i) {
			f[i] %= P;
		}
	}
	else {
		int ifl = qpow(fl, P - 2);
		for (int i = 0; i < fl; ++i) {
			f[i] = f[i] % P * ifl % P;
		}
	}
}
ull ft[N << 2], gt[N << 2];
void mul(int *a, int *b, int *c, int n) {
	initpos(n);
	for (int i = 0; i <= n; ++i) {
		ft[i] = a[i];
	}
	for (int i = 0; i <= n; ++i) {
		gt[i] = b[i];
	}
	NTT(ft, 1);
	NTT(gt, 1);
	for (int i = 0; i < fl; ++i) {
		ft[i] = 1ll * ft[i] * gt[i] % P;
		gt[i] = 0;
	}
	NTT(ft, -1);
	for (int i = 0; i <= n; ++i) {
		c[i] = ft[i];
	}
	memset(ft, 0, sizeof(ull) * fl);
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

int f[N][N], sz[N], num[N];

int vt[N], len;

int pre[N][N], suf[N][N];

int pm[N], sm[N];

int tmp[N], res;

void dfs(int u, int fa) {
	sz[u] = 0;
	num[u] = 1;
	int tot = 0;
	for (int i = hd[u]; i; i = nxt[i]) {
		int v = to[i];
		if (v == fa) {
			continue;
		}
		dfs(v, u);
		sz[u] = max(sz[u], sz[v]);
		tot += sz[v];
		num[u] += num[v];
	}
	++sz[u];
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
	sort(vt + 1, vt + len + 1, [](int x, int y) {
		return sz[x] < sz[y];
	});
	memset(f[u], 0, sizeof(int) * (sz[u] + 1));
	pre[0][0] = suf[len + 1][0] = 1;
	pm[0] = sm[len + 1] = 0;
	for (int i = 1, cur = 0; i <= len; ++i) {
		int v = vt[i];
		for (int j = 0; j <= sz[v]; ++j) {
			for (int k = 0; k <= cur; ++k) {
				reduce(pre[i][j + k], 1ll * f[v][j] * pre[i - 1][k]);
			}
		}
		cur += sz[v];
		pm[i] = cur;
	}
	for (int i = len, cur = 0; i >= 0; --i) {
		int v = vt[i];
		for (int j = 0; j <= sz[v]; ++j) {
			for (int k = 0; k <= cur; ++k) {
				reduce(suf[i][j + k], 1ll * f[v][j] * suf[i + 1][k]);
			}
		}
		cur += sz[v];
		sm[i] = cur;
	}
	for (int i = 1; i <= len; ++i) {
		int v = vt[i];
		mul(pre[i - 1], suf[i + 1], tmp, pm[i - 1] + sm[i + 1]);
		for (int j = 1; j <= sz[v]; ++j) {
			for (int k = 0; k <= tot - sz[v]; ++k) {
				reduce(f[u][j + 1], 1ll * f[v][j] * tmp[k] % P * j % P * inv[j + k]);
				reduce(res, 1ll * f[v][j] * tmp[k] % P * k % P * inv[j + k] % P * num[v]);
			}
		}
	}
	for (int i = 0; i <= len + 1; ++i) {
		memset(pre[i], 0, sizeof(int) * (pm[i] + 1));
		memset(suf[i], 0, sizeof(int) * (sm[i] + 1));
	}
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