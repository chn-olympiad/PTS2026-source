#include <bits/stdc++.h>
#include "starmap.h"
#define SZ(x) (int)(x).size()
#define ALL(x) (x).begin(), (x).end()
using namespace std;
using ll = long long;
using ull = unsigned long long;
using db = double;

void init(int c, int t) {
    return;
}

vector<vector<int>> g;
int ans;
bool vis[(1 << 20) + 3];
map<vector<vector<int>>, bool> mp;
vector<vector<int>> ANS, now;
bool flg;

void dfs(int c, int n, int k, int p) {
	int cnt = 0;
	for (int i = 0; i < n; i++) {
		for (int j = i + 1; j < n; j++) cnt += g[i][j];
	}
	if (cnt > ans) {
		ans = cnt;
		ANS = now;
		if (ans == n * (n - 1) / 2) {
			flg = true;
			return;
		}
	}
	if (c == p) {
		return;
	}
	for (int s = 0; s < (1 << n); s++) {
		if (__builtin_popcount(s) != k) continue;
		if (vis[s]) continue;
		auto t = g;
		auto tmp = g;
		for (int i = 0; i < n; i++) {
			for (int j = i + 1; j < n; j++) {
				if (((s >> i) & 1) && ((s >> j) & 1)) {
					t[i][j] ^= 1;
					t[j][i] ^= 1;
				}
			}
		}
		if (mp[t]) continue;
		vis[s] = true;
		mp[g = t] = true;
		vector<int> vec;
		for (int i = 0; i < n; i++) {
			if ((s >> i) & 1) vec.push_back(i + 1);
		}
		now.push_back(vec);
		dfs(c + 1, n, k, p);
		if (flg) return;
		g = tmp;
		now.pop_back();
		mp[g] = false;
		vis[s] = false;
	}
}

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	g.clear();
	g.shrink_to_fit();
	g.resize(n);
	for (int i = 0; i < n; i++) g[i].resize(n);
    for (int i = 0; i < m; i++) {
    	u[i]--, v[i]--;
    	g[u[i]][v[i]] = g[v[i]][u[i]] = true;
	}
	mp.clear();
	mp[g] = true;
	ans = 0;
	ANS.clear();
	now.clear();
	flg = false;
	for (int i = 0; i < (1 << n); i++) vis[i] = false;
	dfs(0, n, k, p);
	report(ans);
	for (auto it : ANS) {
		invert(it);
	}
}
