#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
using i64 = long long;

const int N = 1E6;

int test;
int h[N], e[N], ne[N], idx;
bool vis[505][505], bad[505][505], st[505];
vector<int> eu;

void init(int c, int t) {
	test = c;
}

void add(int a, int b) {
	e[idx] = b, ne[idx] = h[a], h[a] = idx ++;
}

void dfs(int u) {
	st[u] = 1;
	for (int i = h[u]; ~i; i = ne[i]) {
		int v = e[i];
		if (vis[u][v]) continue;
		vis[u][v] = vis[v][u] = 1;
		h[u] = i, dfs(v);
	}
	eu.push_back(u);
}

bool in_stk[505];
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
	memset(h, -1, sizeof h), idx = 0;
	memset(vis, 0, sizeof vis);
	memset(bad, 0, sizeof bad);
	memset(st, 0, sizeof st);
	memset(in_stk, 0, sizeof in_stk);
	if (k % 2 == 0) report(n * (n - 1) / 2);
	else {
		vector<int> deg(n + 1, ~n & 1);
		for (int i = 0; i < m; i ++)
			deg[u[i]] ^= 1, deg[v[i]] ^= 1;
		int cnt = 0;
		vector<int> pid; 
		for (int i = 1; i <= n; i ++)
			if (deg[i]) cnt ++, pid.push_back(i);
		report(n * (n - 1) / 2 - cnt / 2);
		if (test >= 5 && test <= 7) {
			for (int i = 0; i < m; i ++)
				bad[u[i]][v[i]] = bad[v[i]][u[i]] = true;
			for (int i = 0; i < pid.size(); i += 2)
				bad[pid[i]][pid[i + 1]] = bad[pid[i + 1]][pid[i]] = true;
			for (int i = 1; i <= n; i ++)
				for (int j = 1; j <= n; j ++) if (i != j)
					if (!bad[i][j]) add(i, j);
			for (int i = 1; i <= n; i ++) if (!st[i]) dfs(i);
			
			int s = eu[0];
			for (int i = 1; i < eu.size(); i ++)
				if (eu[i - 1] != s && eu[i] != s)
					invert({eu[i - 1], eu[i], s});
		}
	}
}
/*
6 2 4 3 1 5 2 3 4 6 3 5 6 1
1 3 2 4 1 5 2 6 3 5 4 6 1
3 2 4 3 1 5 2 6 3 5 4 6 1
*/
