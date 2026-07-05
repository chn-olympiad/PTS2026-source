#include <bits/stdc++.h>
#define int long long

using namespace std;

typedef long long ll;

const int N = 5005;
const int Mod = 998244353;

ll qpow(ll a, int b) {
	if (!a) return 0;
	ll res = 1;
	while (b) {
		if (b & 1) res = res * a % Mod;
		a = a * a % Mod, b >>= 1;
	}
	return res;
}

ll getinv(ll a) {
	return qpow(a, Mod - 2);
}

int hd[N], cnt;

struct Edge {
	int to, nx, id;
} e[N << 1];

void add(int u, int v, int id) {
	e[ ++ cnt] = {v, hd[u], id}, hd[u] = cnt;
}

int n, siz[N], SIZ, P;
int mxson[N], len[N];

bool check(int C, int u, int fa) {
	bool lf = 1;
	mxson[u] = 0;
	for (int i = hd[u]; i; i = e[i].nx) {
		int v = e[i].to;
		if (v == fa) continue;
		lf = 0;
		if (C & (1 << (e[i].id - 1))) {
			if (mxson[u]) {
//				printf("C = %d, u = %d, double mxson\n", C, u);
				return 0;
			}
			mxson[u] = v;
//			printf("C = %d, mxson[%d] = %d\n", C, u, v);
		}
		if (!check(C, v, u)) return 0;
	}
	if (!lf && !mxson[u]) return 0;
	return 1;
}

void init(int u, int fa) {
	len[u] = 1; siz[u] = 1;
	for (int i = hd[u]; i; i = e[i].nx) {
		int v = e[i].to;
		if (v == fa) continue;
		init(v, u);
		siz[u] += siz[v];
		if (mxson[u] == v) len[u] = len[v] + 1;
	}
}

void dfs(int u, int fa) {
	int sum = 0; bool lf = 1;
	for (int i = hd[u]; i; i = e[i].nx) {
		int v = e[i].to;
		if (v == fa) continue;
		dfs(v, u);
		lf = 0;
		sum += len[v];
		if (v != mxson[u]) SIZ += siz[v];
	}
	if (lf) return;
//	printf("u = %d, sum = %d, mxson = %d, lenson = %d\n", u, sum, mxson[u], len[mxson[u]]);
	P = P * len[mxson[u]] % Mod * getinv(sum) % Mod;
}

int sol() {
	P = 1, SIZ = 0;
	init(1, 0);
//	for (int i = 1; i <= n; i ++) cout << len[i] << ' ';
//	cout << endl;
	dfs(1, 0);
//	printf("P = %d, SIZ = %d\n\n", P, SIZ);
	return 1ll * P * SIZ % Mod;
}

signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
//	ios::sync_with_stdio(0);
//	cin.tie(0), cout.tie(0);
	int c, T; cin >> c >> T;
	while (T --) {
		cin >> n;
		for (int i = 1; i <= n; i ++) hd[i] = 0;
		for (int i = 1; i <= cnt; i ++) e[i] = {0, 0, 0};
		cnt = 0;
		bool sp = 1;
		for (int i = 1; i < n; i ++) {
			int u, v; cin >> u >> v;
			add(u, v, i), add(v, u, i);
			if (u != i || v != i + 1) sp = 0;
		}
		if (sp) {
			cout << 0 << endl; continue;
		}
		int res = 0;
		for (int i = 0; i < (1 << (n - 1)); i ++) {
			if (!check(i, 1, 0)) continue;
//			printf("heavy:"); for (int j = 1; j < n; j ++) if (i & (1 << (j - 1))) cout << j << ' ';
//			cout << endl;
			res += sol();
			if (res >= Mod) res -= Mod;
		}
		cout << res << endl;
	}
	return 0;
}
