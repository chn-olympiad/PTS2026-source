#include "starmap.h"
#include <bits/stdc++.h>

const int N = 1010;
int C, T, mp[N][N], res, now;
std::vector <int> cho, com;
std::vector <std::vector <int> > ans;

void init(int c, int t) {
	C = c, T = t;
}

void dfs(int dep, int sum, int tot, int n) {
	if (sum > tot) return ;
	if (sum + n - dep + 1 < tot) return ;
	if (dep == n + 1) {
		int cnt = 0;
		for (int i = 0; i < tot; ++i)
			for (int j = i + 1; j < tot; ++j) {
				int u = cho[i], v = cho[j];
				cnt += mp[u][v] ? -1 : 1;
			}
		if (cnt > res) {
			res = cnt;
			com = cho;
		}
		return ;
	}
	dfs(dep + 1, sum, tot, n);
	cho.push_back(dep);
	dfs(dep + 1, sum + 1, tot, n);
	cho.pop_back();
}

void starmap(int n, int m, int k, int p, std::vector <int> u, std::vector <int> v) {
	for (int i = 0; i < m; ++i)
		mp[u[i]][v[i]] = mp[v[i]][u[i]] = 1;
	now = m;
	for (int _ = 0; _ < p; ++_) {
		res = INT_MIN / 2;
		com.clear();
		dfs(1, 0, k, n);
		if (res < 0) break;
		now += res;
		ans.push_back(com);
		for (int i = 0; i < k; ++i)
			for (int j = i + 1; j < k; ++j) {
				int u = com[i], v = com[j];
				mp[u][v] = !mp[u][v], mp[v][u] = !mp[v][u];
			}
	}
	report(now);
	for (std::vector <int> inv : ans)
		invert(inv);
	for (int i = 1; i <= n; ++i)
		for (int j = 1; j <= n; ++j)
			mp[i][j] = 0;
	ans.clear();
}