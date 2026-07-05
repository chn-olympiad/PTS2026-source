#include <iostream>
#include <vector>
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

int c, n, m;
vector<int> e[100001];

namespace Subtask1 {
	int x;
	void calc() {
		for (int i = 1; i <= n; ++i) {
			if ((int)e[i].size() == n - 1) {
				x = i;
				break;
			}
		}
		while (m--) {
			int s = read(), t = read(),
				ox = read(), oy = read(), r = read();
			if (ox) {
				if (oy) {
					if (t == s) {
						puts("1");
					} else if (s == x or t == x) {
						printf("%d\n", 2 + 2 * (r > 1));
					} else {
						printf("%d\n", 3 + 4 * (r > 1) + 2 * (r > 2));
					}
				} else {
					if (t == s) {
						puts("1");
					} else if (s == x or t == x) {
						printf("%d\n", 1 + (r > 1));
					} else {
						printf("%d\n", 1 + (r > 1) + (r > 2));
					}
				}
			} else {
				if (oy) {
					if (r == 1) {
						puts("1");
					} else if (r == 2) {
						if (s == x and t == x) {
							puts("1");
						} else if (s == x or t == x) {
							puts("2");
						} else {
							puts((s == t) ? "1" : "2");
						}
					} else {
						puts((s == t) ? "1" : ((s == x or t == x) ? "2" : "3"));
					}
				} else {
					if (s == x) {
						printf("%d\n", (t == x) or (r > 1));
					} else {
						printf("%d\n", (t == s) ? 1 : ((t == x and r > 1) or (r > 2)));
					}
				}
			}
		}
	}
}

namespace Subtask2 {
	int d[100001], f[100001], sz[100001], top[100001], son[100001], lyl[100001], tot;
	void dfs1(int u, int fa) {
		d[u] = d[f[u] = fa] + 1, sz[u] = 1;
		for (int v : e[u]) {
			if (v == fa) {
				continue;
			}
			dfs1(v, u), sz[u] += sz[v];
			if (sz[v] > sz[son[u]]) {
				son[u] = v;
			}
		}
	}
	void dfs2(int u, int topf) {
		lyl[u] = ++tot, top[u] = topf;
		if (son[u]) {
			dfs2(son[u], topf);
		}
		for (int v : e[u]) {
			if (v == f[u] or v == son[u]) {
				continue;
			}
			dfs2(v, v);
		}
	}
	int LCA(int u, int v) {
		while (top[u] != top[v]) {
			while (d[top[u]] < d[top[v]]) {
				swap(u, v);
			}
			u = f[top[u]];
		}
		return (lyl[u] > lyl[v]) ? v : u;
	}
	int dis(int u, int v) {
		return d[u] + d[v] - 2 * d[LCA(u, v)] + 1;
	}
	void calc() {
		dfs1(1, 0), dfs2(1, 1);
		while (m--) {
			int s = read(), t = read(),
				ox = read(), oy = read();
			read();
			if (ox and oy) {
				printf("%d\n", dis(s, t));
			} else if (ox or oy) {
				puts("1");
			} else {
				printf("%d\n", (s == t));
			}
		}
	}
}

void init() {
	c = read(), n = read();
	for (int i = 1; i < n; ++i) {
		int u = read(), v = read();
		e[u].push_back(v), e[v].push_back(u);
	}
	m = read();
}

void calculate() {
	if (c == 1) {
		Subtask1::calc();
	} else if (c == 2) {
		Subtask2::calc();
	}
}

void solve() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	init(), calculate();
}

int main() {
	solve();
	return 0;
}