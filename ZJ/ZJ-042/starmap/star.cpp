#include "starmap.h"
#include <bits/stdc++.h>
void init(int c, int t) {}

namespace {
	int g[512][512], d[512];
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	for(int i = 1; i <= n; i++)
		d[i] = 0;
	for(int i = 1; i <= n; i++)
		for(int j = 1; j <= n; j++)
			g[i][j] = 0;
	for(int i = 0; i < m; i++)
		g[u[i]][v[i]] = g[v[i]][u[i]] = 1, d[u[i]]++, d[v[i]]++;
	int cnt[2] = {};
	for(int i = 1; i <= n; i++)
		cnt[(n - 1 - d[i]) & 1]++;
	printf("k=%d %d\n", k, cnt[1]);
	report(n * (n - 1) / 2 - cnt[1] / 2 - (cnt[1] % 4 == 2));
}
