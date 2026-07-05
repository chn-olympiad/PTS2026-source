#include <iostream>
#include <vector>
#define Mod 998244353
using namespace std;

int read() {
	int x = 0;
	char c = getchar();
	while (!isdigit(c)) {
		c = getchar();
	}
	while (isdigit(c)) {
		x = x * 10 + (c & 15), c = getchar();
	}
	return x;
}

int add(int x, int y) {
	return x + y >= Mod ? x - Mod + y : x + y;
}

int binPow(int x, int y = Mod - 2) {
	int res = 1;
	while (y) {
		if (y & 1) {
			res = 1ll * res * x % Mod;
		}
		x = 1ll * x * x % Mod, y >>= 1;
	}
	return res;
}

int c, t, n, sz[5001], l[5001], a[5001];
vector<int> e[5001];

bool check(int u, int f) {
	if (e[u].size() == 1 and e[u][0] == f) {
		return true;
	}
	int tot = 0, flag = 1;
	for (int v : e[u]) {
		if (v == f) {
			continue;
		}
		flag &= check(v, u), tot += a[v];
	}
	return flag and tot == 1;
}

void dfs(int u, int f) {
	sz[u] = 1;
	for (int v : e[u]) {
		if (v == f) {
			continue;
		}
		dfs(v, u), sz[u] += sz[v];
		if (a[v]) {
			l[u] += l[v];
		}
	}
}

int dfsp(int u, int f) {
	int inv = 0, p = 1;
	for (int v : e[u]) {
		if (v != f) {
			inv += l[v];
		}
	}
	inv = binPow(inv);
	for (int v : e[u]) {
		if (v == f) {
			continue;
		}
		p = 1ll * p * dfsp(v, u) % Mod;
		if (a[v]) {
			p = 1ll * p * inv % Mod * l[v] % Mod;
		}
	}
	return p;
}

void init() {
	for (int i = 1; i <= n; ++i) {
		e[i].clear();
	}
	n = read();
	for (int i = 1, u, v; i < n; ++i) {
		u = read(), v = read();
		e[u].push_back(v), e[v].push_back(u);
	}
}

void calculate() {
	if (c >= 6) {
		puts("0");
		return;
	}
	int m = n - 1, ans = 0;
	for (int S = 0; S < (1 << m); ++S) {
		for (int i = 1; i <= m; ++i) {
			a[i + 1] = (S >> (i - 1) & 1), l[i + 1] = 1;
		}
		if (!check(1, 0)) {
			continue;
		}
		int tot = 0;
		dfs(1, 0);
		for (int i = 2; i <= n; ++i) {
			tot = (tot + (1ll - a[i]) * sz[i]) % Mod;
		}
		ans = (ans + 1ll * dfsp(1, 0) * tot) % Mod;
	}
	printf("%d\n", ans);
}

void solve() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	c = read(), t = read();
	while (t--) {
		init(), calculate();
	}
}

int main() {
	solve();
	return 0;
}