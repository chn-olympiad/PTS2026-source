#include "starmap.h"
#include <bits/stdc++.h>

#define debug(...) fprintf(stderr, __VA_ARGS__)

using namespace std;

void init(int c, int t) {
    return;
}

constexpr int MaxN = 505;

vector <vector <int>> mp;
vector <vector <int>> opt;

void trans(vector <int> evt) {
	for (auto u : evt) for (auto v : evt) if (u < v) {
		mp[u][v] ^= 1;
		mp[v][u] ^= 1;
	}
}

int N;

int calc() {
	int res = 0;
	for (int i = 1; i <= N; i++)
		for (int j = i + 1; j <= N; j++)
			res += mp[i][j];
	return res; 
}

vector <int> may[1000];
int lim;

map <vector <vector <int>>, bool> vis; 

int ans = 0, P;
vector <vector <int>> res;

void dfs(int step) {
	if (vis.count(mp) || step > P) return;
//	debug(" mp[] = ");
//	for (auto i : mp) {
//		for (auto j : i)
//			debug("%d ", j);
//		debug("\n");
//	}
	vis[mp] = true;
	if (ans < calc()) {
		ans = calc();
		res = opt;
	}
//	debug(" lim = %d\n", lim);
	for (int i = 1; i <= lim; i++) {
//		debug(" trans may[%d]\n", i);
		trans(may[i]);
		opt.emplace_back(may[i]);
		dfs(step + 1);
		trans(may[i]);
		opt.pop_back();
	}
}

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	vis.clear();
	P = p, N = n;
//	report(n * (n - 1) / 2);
	ans = 0;
	res.resize(0);
	opt.resize(0);
	mp.resize(0);
	mp.resize(n + 1);
	for (int i = 1; i <= n; i++)
		mp[i].resize(n + 1, 0);
	for (int i = 0; i < m; i++) {
		mp[u[i]][v[i]] = 1;
		mp[v[i]][u[i]] = 1;
	} 
	for (int S = 0; S < (1 << n); S++) {
		if (__builtin_popcount(S) != k) continue;
		++ lim;
		may[lim].resize(0);
		for (int i = 0; i < n; i++) if ((S >> i) & 1)
			may[lim].emplace_back(i + 1);
	}
	
//	debug(" lim = %d\n", lim);
//	for (int i = 1; i <= lim; i++) {
//		for (auto j : may[i]) debug("%d ", j);
//		debug("\n");
//	}
	
	dfs(0);
//	debug(" ans = %d\n", ans);
//	for (auto i : res) {
//		for (auto j : i) debug("%d ", j);
//		debug("\n");
//	}
	report(ans);
	for (int i = 0; i < (int)res.size(); i++) {
		invert(res[i]);
	}
}
