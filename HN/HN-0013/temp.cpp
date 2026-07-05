#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
vector<int> b;
bool fl, vis[505][505];
vector<vector<int>> ans;
int n, m, k, p, res, cur;
void init(int c, int t) {
	return;
}
void dfs(int x) {
	if(fl || b.size() + n - x + 1 < k)
		return;
	if(x > n || b.size() == k) {
		assert(b.size() == k);
		ans.push_back(b), fl = 1;
		for(int i : b)
			for(int j : b)
				vis[i][j] ^= 1;
		return;
	}
	int tmp = cur;
	for(int i : b)
		if(vis[i][x])
			cur++;
	if((cur << 1) < k * (k - 1) / 2)
		b.push_back(x), dfs(x + 1), b.pop_back();
	return cur = tmp, dfs(x + 1);
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
	::n = n, ::m = m, ::k = k, ::p = p;
	for(int i = 0; i <= n; i++)
		for(int j = 0; j <= n; j++)
			vis[i][j] = 0;
	for(int i = 0; i < m; i++)
		vis[u[i]][v[i]] = vis[v[i]][u[i]] = 1;
	res = 0, ans.clear();
	do {
		b.clear(), cur = fl = 0, dfs(1);
	}while(fl);
	for(int i = 1; i < n; i++)
		for(int j = i + 1; j <= n; j++)
			if(vis[i][j])
				res++;
	report(res);
	for(auto i : ans)
		invert(i);
	return;
}