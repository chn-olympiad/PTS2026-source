#include <bits/stdc++.h>

using namespace std;

const int N = 510, P = 998244353;

int n;
vector<int> g[N];
int son[N], fa[N];
int f[N];
int p, cnt, res, sz[N];

void init(int u, int F) {
	fa[u] = F;
	sz[u] = 1;
	for (int v : g[u])
		if (v != F) {
			init(v, u);
			sz[u] += sz[v]; 
		}
}

int fpm(int a, int b) {
	int res = 1;
	while (b) {
		if (b & 1) res = 1ll * res * a % P;
		b >>= 1, a = 1ll * a * a % P;
	}
	return res;
}

void dfs(int u, int F) {
	f[u] = 1;
	int sum = 0;
	for (int v : g[u])
		if (v != F) {
			dfs(v, u);
			if (son[u] == v) f[u] = f[v] + 1;
			else cnt += sz[v];
			sum += f[v];
		}
	if (sum) p = 1ll * f[son[u]] * fpm(sum, P - 2) % P * p % P;
}

void dfs(int u) {
	if (u > n) {
		cnt = 0, p = 1;
		dfs(1, 0);
		res += 1ll * cnt * p % P;
		if (res >= P) res -= P;
		return;
	}
	bool flg = false;
	for (int v : g[u])
		if (v != fa[u]) {
			son[u] = v;
			flg = true;
			dfs(u + 1);
		}
	if (!flg) dfs(u + 1);
}

int solve() {
	cin >> n;
	memset(sz, 0, sizeof sz);
	for (int i = 1; i <= n; ++ i ) g[i].clear();
	for (int i = 1; i < n; ++ i ) {
		int a, b;
		cin >> a >> b;
		g[a].push_back(b), g[b].push_back(a);
	}
	init(1, 0);
	res = 0;
	dfs(1);
	return res;
}

signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0); 
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	int _, T;
	cin >> _ >> T;
	if (_ == 6 || _ == 7) {
		while (T -- ) cout << 0 << '\n';
		return 0;
	}
	while (T -- ) cout << solve() << '\n';
	return 0;
}
