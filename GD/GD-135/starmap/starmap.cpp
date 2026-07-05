#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
const int N = 505;

int cc;
void init(int c, int t) {
	cc = c;
    return;
}
bitset<N> g[N];
vector<int> res;
vector<vector<int>> ans;
bool ok;
int ans2;
void dfs(int st, int n, int kk, vector<int> &chs) {
	if(n-st+1 < kk-chs.size()) return;
	if(chs.size() == kk) {
		int x = 0;
		int add = 0;
		for(int i : chs) for(int j : chs) {
			if(i == j) continue;
			x += g[i][j], add += g[i][j] ? -1 : 1;
		}
		if(add > 0) {
			ok = 1;
			ans2 += add/2;
			for(int i : chs) for(int j : chs) if(i != j) g[i][j] = g[i][j]^1;
			ans.emplace_back(chs);
		} 
		return;
	}
	for(int i = st; i <= n; i++) {
		chs.emplace_back(i);
		dfs(i+1, n, kk, chs);
		chs.pop_back();
	}
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
	ans.clear();
	for(int i = 1; i <= n; i++) g[i].reset();
	for(int i = 0; i < m; i++) {
		g[u[i]][v[i]] = 1;
		g[v[i]][u[i]] = 1;
	}
	ans2 = m;
	ok = 1;
	while(ok && ans.size() <= p) {
		vector<int> tmp;
		ok = 0, dfs(1, n, k, tmp);
	}
	report(ans2);
	for(const auto &it : ans) {
		invert(it);
	}	
}

/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
*/
