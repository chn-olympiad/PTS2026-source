#include "starmap.h"
#include <vector>
#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>

void init(int c, int t) {
    return;
}

namespace solve1 {
	const int N = 510;
	int n, m, k, p, cnt0, cnt1, to[N];
	bool vis[N][N];
	std::vector < int > vec0, vec1;
	std::vector < int > eg[N];
	void Main() {
		for (int i = 1; i <= n; i++) {
			if ((n - 1 - int(eg[i].size())) & 1) {
				cnt1++;
				if (~cnt1 & 1) to[vec1.back()] = i;
				vec1.push_back(i);
			} else cnt0++, vec0.push_back(i); 
		}
		for (int x = 1; x <= n; x++)
			for (int to : eg[x]) vis[x][to] = true;
		int pos = 1;
		if (cnt1 == n || cnt1 & 1) {
			report((n - 1) * (n - 2) / 2 + cnt0 + (cnt1 - 1) / 2);
			pos = vec1.back();
		} else {
			report((n - 1) * (n - 2) / 2 + (cnt0 - 1) + cnt1 / 2);
			pos = vec0[0];
		}
		for (int i = 1; i <= n; i++) 
			for (int j = i + 1; j <= n; j++) {
				if (i == pos || j == pos) continue;
				if (to[i] == j) {
					if (vis[i][j]) invert({pos, i, j});
				} else {
					if (!vis[i][j]) invert({pos, i, j});
				}
			}
		cnt0 = cnt1 = 0;
		for (int i = 1; i <= n; i++) eg[i].clear(), to[i] = 0;
		memset(vis, 0, sizeof(vis));
		vec0.clear(), vec1.clear();
	}
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    if (k == 3) {
    	solve1::n = n; solve1::m = m; solve1::k = k; solve1::p = p;
    	for (int i = 0; i < m; i++) solve1::eg[u[i]].push_back(v[i]), solve1::eg[v[i]].push_back(u[i]);
    	return solve1::Main();
	} else {
		std::vector < int > deg(n + 1, 0); 
		int ans = 0;
		for (int i = 0; i < m; i++) 
			deg[u[i]]++, deg[v[i]]++; 
		for (int i = 1; i <= n; i++) {
			int x = n - 1 - deg[i], y = deg[i];
			int cnt = (x / (k - 1));
			x -= cnt * (k - 1);
			if (x >= y) cnt += x - y;
			ans += cnt + deg[i]; 
		}
		report(ans / 2);
	}
}
