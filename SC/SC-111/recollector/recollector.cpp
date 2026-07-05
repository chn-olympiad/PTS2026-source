#include <cstdio>
#include <vector>

const int Mod = 998244353;

int read() {
	int num = 0;
	char c = getchar();
	while (c < '0' || c > '9') {
		c = getchar();
	}
	while (c >= '0' && c <= '9') {
		num = num * 10 + (c & 15), c = getchar();
	}
	return num;
}

int max(int x, int y) {
	return ((x > y) ? x : y);
}

void add(int &x, int y) {
	x += y, x -= ((x >= Mod) ? Mod : 0);
	return;
} 

int n, head[5000], to[10000], nxt[10000], f[5000][5001], len[5000], sz[5000], inv[5001], g[5000][5001], h[5001], w[5000];

void addEdge(int id, int u, int v) {
	to[id] = v, nxt[id] = head[u], head[u] = id;
	return;
}

void init() {
	n = read();
	for (int i = 0; i < n; i ++) {
		head[i] = len[i] = 0;
		for (int j = 1; j <= n; j ++) {
			f[i][j] = g[i][j] = 0;
		}
	}
	for (int i = 1; i < n; i ++) {
		int u = read() - 1, v = read() - 1;
		addEdge(i << 1, u, v), addEdge(i << 1 | 1, v, u);
	}
	inv[1] = 1;
	for (int i = 2; i <= n; i ++) {
		inv[i] = Mod - 1ll * Mod / i * inv[Mod % i] % Mod;
	}
	return;
}

void dfsInit(int id, int fa) {
	std::vector<int> sons;
	for (int i = head[id]; i; i = nxt[i]) {
		if (to[i] == fa) {
			continue;
		}
		int son = to[i];
		w[son] = 1, dfsInit(son, id), sons.push_back(son), len[id] = max(len[id], len[son]);
	}
	len[id] ++;
	if (sons.empty()) {
		f[id][1] = 1;
		return;
	}
	sz[sons[0]] = len[sons[0]];
	for (int i = 1; i <= len[sons[0]]; i ++) {
		g[sons[0]][i] = f[sons[0]][i]; 
	}
	for (int i = 1; i < sons.size(); i ++) {
		int lft = sons[i - 1], rgt = sons[i];
		sz[rgt] = sz[lft] + len[rgt];
		for (int j = 0; j <= sz[rgt]; j ++) {
			g[rgt][j] = 0;
		}
		for (int j = 1; j <= sz[lft]; j ++) {
			for (int k = 1; k <= len[rgt]; k ++) {
				g[rgt][j + k] = (g[rgt][j + k] + 1ll * g[lft][j] * f[rgt][k]) % Mod;
			}
		}
	}
	for (int i = 1; i <= sz[sons.back()]; i ++) {
		h[i] = 1;
	}
	for (int i = sons.size() - 1; i; i --) {
		int lft = sons[i - 1], rgt = sons[i];
		for (int j = 1; j <= len[rgt]; j ++) {
			int val = 0;
			for (int k = 1; k <= sz[lft]; k ++) {
				val = (val + 1ll * j * inv[j + k] % Mod * g[lft][k] % Mod * h[j + k]) % Mod;
			}
			w[rgt] = (w[rgt] + 1ll * (Mod - val) * f[rgt][j]) % Mod;
			f[id][j + 1] = (f[id][j + 1] + 1ll * val * f[rgt][j]) % Mod;
		}
		for (int j = 1; j <= sz[lft]; j ++) {
			h[j] = 0;
			for (int k = 1; k <= len[rgt]; k ++) {
				h[j] = (h[j] + 1ll * j * inv[j + k] % Mod * f[rgt][k] % Mod * h[j + k]) % Mod;
			}
		}
	}
	for (int i = 1; i <= len[sons[0]]; i ++) {
		w[sons[0]] = (w[sons[0]] + 1ll * (Mod - h[i]) * f[sons[0]][i]) % Mod;
		f[id][i + 1] = (f[id][i + 1] + 1ll * h[i] * f[sons[0]][i]) % Mod;
	}
	return;
}

void dfs(int id, int fa) {
	for (int i = head[id]; i; i = nxt[i]) {
		if (to[i] ^ fa) {
			add(w[to[i]], w[id]), dfs(to[i], id);
		}
	}
	return;
}

void calculate() {
	dfsInit(0, -1), dfs(0, -1);
	int ans = 0;
	for (int i = 0; i < n; i ++) {
		add(ans, w[i]);
	}
	printf("%d\n", ans);
	return;
}

void solve() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	read();
	int T = read();
	while (T --) {
		init(), calculate();
	}
	return;
}

int main() {
	solve();
	return 0;
}