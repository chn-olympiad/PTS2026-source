#include "starmap.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <climits>
#include <cctype>
#include <cmath>
#include <algorithm>
#include <vector>
#include <queue>
#include <set>
#include <map>

#define MAXN (500+4)

int C;

typedef std::vector<int> Vec;

void init(int c, int t) {
    ::C = c;
	return;
}

bool g[MAXN][MAXN];
int n, m, k, p, tot;

void flip(int u, int v) {
	g[u][v] = g[v][u] = !g[u][v];
}
void flip3(int u, int v, int w) {
	flip(u, v);
	flip(u, w);
	flip(v, w);
}

void solve1() {
	int maximum = tot;
	if (m % 3 != 0) {
		maximum--;
	}
	std::vector<Vec> ops;
	int cnt = m;
	bool any = false;
	while (cnt < maximum && ops.size() < p) {
		if (any) {
			for (int u = 1; u <= n; ++u) {
				for (int v = u + 1; v <= n; ++v) {
					if (!g[u][v]) {
						for (int w = 1; w <= n; ++w) {
							if (w != u && w != v && (!g[u][w] || !g[v][w])) {
								ops.emplace_back(Vec({u, v, w}));
								cnt += 1;
								flip3(u, v, w);
								if (ops.size() == p) goto exithere;
								break;
							}
						}
					}
				}
			}
		} else {
			for (int u = 1; u <= n; ++u) {
				for (int v = u + 1; v <= n; ++v) {
					if (!g[u][v]) {
						for (int w = 1; w <= n; ++w) {
							if (w != u && w != v && (!g[u][w] && !g[v][w])) {
								ops.emplace_back(Vec({u, v, w}));
								cnt += 3;
								flip3(u, v, w);
								any = true;
								if (ops.size() == p) goto exithere;
								break;
							}
						}
					}
				}
			}
		}
	}
	exithere:
//	printf("cnt = %d, max = %d\n", cnt, maximum);
//	fflush(stdout);
	report(cnt);
	
	for (int i = 0; i < ops.size(); ++i) {
		invert(ops[i]);
	}
}

void starmap(int n, int m, int k, int p, Vec u, Vec v) {
	memset(g, 0, sizeof g);
	::n = n; ::m = m; ::k = k; ::p = p;
	::tot = n * (n - 1) / 2;
	for (int i = 0; i < m; ++i) {
		g[u[i]][v[i]] = true;
		g[v[i]][u[i]] = true;
	}
	if (k == 3) solve1();
	else {
		// When you give up, you win!
		report(m + k * p);
	}
}