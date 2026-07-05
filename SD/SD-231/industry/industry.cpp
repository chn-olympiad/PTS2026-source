#include <bits/stdc++.h>

using namespace std;

using ll = long long;

namespace PTqwq {
	
int readqwq() {
	int x = 0;
	bool f = false;
	char c = getchar();
	for (; c < '0' || c > '9'; c = getchar()) f |= (c == '-');
	for (; c >= '0' && c <= '9'; c = getchar()) x = (x << 1) + (x << 3) + (c - '0');
	if (f) {
		x = -x;
	}
	return x;
}

ll readllqwq() {
	ll x = 0;
	bool f = false;
	char c = getchar();
	for (; c < '0' || c > '9'; c = getchar()) f |= (c == '-');
	for (; c >= '0' && c <= '9'; c = getchar()) x = (x << 1) + (x << 3) + (c - '0');
	if (f) {
		x = -x;
	}
	return x;
}

const int N = 1e5 + 50;
const int B = 21;

int n;
vector<int> g[N];

namespace Subtask1 {
	int anc[B][N], dep[N];
	void dfs(int u, int fa, int curd) {
		anc[0][u] = fa;
		dep[u] = curd;
		for (auto v : g[u]) {
			if (v != fa) {
				dfs(v, u, curd + 1);
			}
		}
	}
	int qrylca(int u, int v) {
		if (dep[u] > dep[v]) swap(u, v);
		for (int i = B - 1; i >= 0; -- i) {
			if (dep[anc[i][v]] >= dep[u]) v = anc[i][v];
		}
		if (u == v) return u;
		for (int i = B - 1; i >= 0; -- i) {
			if (anc[i][u] != 0 && anc[i][v] != 0 && anc[i][u] != anc[i][v]) {
				u = anc[i][u]; v = anc[i][v];
			}
		}
		return anc[0][u];
	}
	void slvQry() {
		for (int i = 0; i < B; ++ i) {
			for (int x = 0; x <= n; ++ x) {
				anc[i][x] = 0;
			}
		}
		dep[0] = 0;
		dfs(1, 0, 1);
		for (int i = 1; i < B; ++ i) {
			for (int x = 0; x <= n; ++ x) {
				anc[i][x] = anc[i - 1][anc[i - 1][x]];
			}
		}
		int m = readqwq();
		for (int i = 1; i <= m; ++ i) {
			int u = readqwq();
			int v = readqwq();
			int p = readqwq();
			int q = readqwq();
			int r = readqwq();
			int ans = 1;
			if (p == 1 && q == 1) {
				ans = dep[u] + dep[v] - 2 * dep[qrylca(u, v)] + 1;
			}
			if (p == 0 && q == 0 && u != v) {
				ans = 0;
			}
			printf("%d\n", ans);
		}
	}
}

namespace Subtask2 {
	int adj[100][100], anc[100];
	vector<int> ord, sta[100];
	void dfs(int u, int fa) {
		ord.push_back(u);
		sta[u].clear();
		anc[u] = fa;
		for (auto v : g[u]) {
			if (v != fa) {
				dfs(v, u);
				for (auto x : sta[v]) {
					sta[u].push_back(x);
				}
				sta[u].push_back(v);
			}
		}
	}
	int qry(int u, int v) {
		vector<int> ordu = sta[u];
		vector<int> ordv = sta[v];
		sort(ordu.begin(), ordu.end(), [&](int x, int y) {
			return (adj[x][y] == 1);
		});
		sort(ordv.begin(), ordv.end(), [&](int x, int y) {
			return (adj[x][y] == 1);
		});
		if (ordu == ordv) {
			return 0;
		}
		int l = ordu.size(), r = ordv.size();
		for (int i = 0; i < min(l, r); ++ i) {
			if (adj[ordu[i]][ordv[i]] != 0) {
				return adj[ordu[i]][ordv[i]];
			}
		}
		if (l < r) {
			return -1;
		}
		if (l > r) {
			return 1;
		}
		return 0;
	}
	void slvQry() {
		int m = readqwq();
		for (int i = 1; i <= m; ++ i) {
			int u = readqwq();
			int v = readqwq();
			int p = readqwq();
			int q = readqwq();
			int r = readqwq();
			ord.clear();
			dfs(u, 0);
			for (int x = 1; x <= n; ++ x) {
				for (int y = 1; y <= n; ++ y) {
					adj[x][y] = (x != y ? -2 : 0);
				}
			}
			reverse(ord.begin(), ord.end());
			for (auto x : ord) {
				for (auto y : ord) {
					adj[x][y] = qry(x, y);
				}
			}
			int ans = 1;
			for (int z = 1; z <= n; ++ z) {
				if (adj[v][z] == -1) {
					ans ++;
				}
			}
			if (ans <= r) {
				printf("1\n");
			} else {
				printf("0\n");
			}
		}
	}
}

void Solve() {
	int curC = readqwq();
	n = readqwq();
	for (int i = 1; i < n; ++ i) {
		int u = readqwq();
		int v = readqwq();
		g[u].push_back(v);
		g[v].push_back(u);
	}
	
	if (curC == 2) {
		Subtask1::slvQry();
		return;
	}
	Subtask2::slvQry();
}
	
}

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	
	PTqwq::Solve();
	
	return 0;
}
