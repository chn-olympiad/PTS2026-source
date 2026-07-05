#include "starmap.h"
#include <bits/stdc++.h>
void init(int c, int t) {}

namespace {
	int g[512][512], e[512][512];
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	for(int i = 1; i <= n; i++)
		for(int j = 1; j <= n; j++)
			g[i][j] = 0;
	for(int i = 0; i < m; i++)
		g[u[i]][v[i]] = g[v[i]][u[i]] = 1;
	if(k == 3) {
		bool outp = false;
		auto use = [&](int x, int y) -> void {
			if(outp)
				invert(std::vector<int> {1, x, y});
			e[1][x] ^= 1, e[1][y] ^= 1, e[x][y] ^= 1;
		};
		for(int op : {0, 1}) {
			outp = op;
			for(int i = 1; i <= n; i++)
				for(int j = 1; j <= n; j++)
					e[i][j] = g[i][j];
			for(int i = 2; i <= n; i++)
				for(int j = i + 1; j <= n; j++)
					if(e[i][j] == false)
						use(i, j);
			int lst = -1;
			for(int i = 2; i <= n; i++)
				if(e[1][i] == false)
					if(lst != -1)
						use(lst, i), lst = -1;
					else
						lst = i;
			if(op == 0) {
				int res = 0;
				for(int i = 1; i <= n; i++)
					for(int j = i + 1; j <= n; j++)
						res += e[i][j];
				report(res);
			}
		}
	} else
		report(0);
}
