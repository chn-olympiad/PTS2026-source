#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
double cl;
vector<int> b;
bool fl, vis[505][505];
vector<vector<int>> ans;
int n, m, k, p, res, cur;
void init(int c, int t) {
	return;
}
void dfs(int x) {
	if(fl || b.size() + n - x + 1 < k || (double)clock() / CLOCKS_PER_SEC -cl > 0.5)
		return;
	if(x > n || b.size() == k) {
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
	ans.clear(), res = 0;
	if(k == 3) {
		for(int x = 1; x <= n && p; x++)
			for(int y = 1; y < x && p; y++)
				for(int z = 1; z < y && p; z++)
					if(!vis[x][y] && !vis[x][z] && !vis[y][z]) {
						ans.push_back({x, y, z});
						vis[x][y] = vis[y][x] = vis[x][z] = vis[z][x] = vis[y][z] = vis[z][y] = 1, p--;
					}
		for(int x = 1; x <= n; x++)
			for(int y = 1; y < x; y++) {
				vector<int> v;
				for(int i = 1; i <= n; i++)
					if((i ^ x) && (i ^ y) && !vis[i][x] && !vis[i][y])
						v.push_back(i);
				for(int i = 1; i < v.size() && p; i += 2)
					ans.push_back({x, y, v[i - 1]}), ans.push_back({x, y, v[i]}),
					vis[x][v[i - 1]] = vis[v[i - 1]][x] = vis[y][v[i - 1]] = vis[v[i - 1]][y] = 
					vis[x][v[i]] = vis[v[i]][x] = vis[y][v[i]] = vis[v[i]][y] = 1, p--;
			}
		for(int x = 1; x <= n; x++)
			for(int y = 1; y < x; y++) {
				vector<int> v;
				int id = -1;
				for(int i = 1; i <= n; i++)
					if((i ^ x) && (i ^ y)) {
						if(!vis[i][x] && !vis[i][y])
							v.push_back(i);
						else if(!vis[i][x] || !vis[i][y])
							id = i;
					}
				if(v.size() && ~id && p) {
					ans.push_back({x, y, id}), ans.push_back({x, y, v[0]}),
					vis[x][v[0]] = vis[v[0]][x] = vis[y][v[0]] = vis[v[0]][y] = 1;
					vis[x][id] ^= 1, vis[id][x] ^= 1, vis[id][y] ^= 1, vis[y][id] ^= 1, p--;
				}
			}
		for(int x = 1; x <= n; x++)
			for(int y = 1; y < x; y++) {
				vector<int> v;
				for(int i = 1; i <= n; i++)
					if((i ^ x) && (i ^ y) && !vis[i][x] && !vis[i][y])
						v.push_back(i);
				if(v.size() && p) {
					ans.push_back({x, y, v[0]});
					vis[x][v[0]] = vis[v[0]][x] = vis[y][v[0]] = vis[v[0]][y] = 1, vis[x][y] ^= 1, vis[y][x] ^= 1;
					p--;
				}
			}
		for(int i = 1; i <= n; i++)
			for(int j = 1; j < i; j++)
				if(vis[i][j])
					res++;
		report(res);
		for(auto i : ans)
			invert(i);
		return;
	}
	cl = (double)clock() / CLOCKS_PER_SEC;
	do {
		b.clear(), cur = fl = 0, dfs(1), p--;
	}while(fl && p && (double)clock() / CLOCKS_PER_SEC - cl < 0.5);
	for(int i = 1; i < n; i++)
		for(int j = i + 1; j <= n; j++)
			if(vis[i][j])
				res++;
	report(res);
	for(auto i : ans)
		invert(i);
	return;
}