#include <bits/stdc++.h>
#include "starmap.h"

using namespace std;

const int N = 510;

struct Info {
	int m;
	// vector<vector<int>> opt;
	void init() { 
		m = 0; 
		// opt.clear(); 
	}
} ans, a;

void update(Info &a, Info b) { if (b.m > a.m) a = b; }
void init(int c, int t) { return; }
void dfs(int step);

int k, p, n;
bool g[N][N];

void choose(int step, int x, vector<bool> used, vector<int> c) {
	if (x == k) {
		// printf("step : %d\n", step);
		// for (int i = 0; i < k; i++)
		// 	printf("%d ", c[i]);
		// printf("\n");
		for (int i = 0; i < k; i++)
			for (int j = i + 1; j < k; j++)
				if (!g[c[i]][c[j]])
					g[c[i]][c[j]] = g[c[j]][c[i]] = true, a.m += 2;
				else
					g[c[i]][c[j]] = g[c[j]][c[i]] = false, a.m -= 2;
		// a.opt.push_back(c);
		dfs(step + 1);
		// a.opt.pop_back();
		for (int i = 0; i < k; i++)
			for (int j = i + 1; j < k; j++)
				if (!g[c[i]][c[j]])
					g[c[i]][c[j]] = g[c[j]][c[i]] = true, a.m += 2;
				else
					g[c[i]][c[j]] = g[c[j]][c[i]] = false, a.m -= 2;
		return;
	}
	int st = !x ? 1 : c[x - 1] + 1;
	for (int i = st; i <= n; i++) if (!used[i]) {
		used[i] = true;
		c.push_back(i);
		choose(step, x + 1, used, c);
		used[i] = false;
		c.pop_back();
	}
}

void dfs(int step) {
	update(ans, a);
	if (step == p + 1) return;
	choose(step, 0, vector<bool>(n + 1, false), vector<int>());
}

void starmap(int n_, int m, int k_, int p_, 
	vector<int> u, vector<int> v) {
	n = n_, k = k_, p = p_;
	for (int i = 0; i < m; i++) 
		g[u[i]][v[i]] = g[v[i]][u[i]] = true;
	ans.init();
	for (int i = 1; i <= n; i++)
		for (int j = 1; j <= n; j++)
			ans.m += g[i][j];
	a = ans;
	dfs(1);
	report(ans.m >> 1);
	// for (auto i : ans.opt) {
	// 	invert(i);
	// }
}