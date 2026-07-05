#include "starmap.h"
#include <bits/stdc++.h>

using namespace std;

void init(int c, int t) {
	
}

const int N = 510, M = 2.1e7;

bool st[N][N];
vector<int> cur;
int idx;
vector<int> g[N][N];
int K, nn;
int sum[M];
vector<int> v[M];

void dfs(int u, int cnt) {
	if (u > nn) {
		
		idx ++ ;
		v[idx] = cur;
		for (int i = 0; i < cnt; ++ i )
			for (int j = i + 1; j < cnt; ++ j ) {
				g[cur[i]][cur[j]].push_back(idx);
				sum[idx] += st[cur[i]][cur[j]] == 0;
			}
		return;
	}
	
	if (nn - u + 1 + cnt < K) return;
	if (cnt > K) return;
	dfs(u + 1, cnt);
	cur.push_back(u);
	dfs(u + 1, cnt + 1); 
	cur.pop_back();
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
	K = k, nn = n;
	memset(st, 0, sizeof st);
	memset(sum, 0, sizeof sum);
	idx = 0;
	for (int i = 1; i <= n; ++ i )
		for (int j = 1; j <= n; ++ j ) g[i][j].clear(); 
	for (int i = 0; i < m; ++ i ) {
		st[u[i]][v[i]] = st[v[i]][u[i]] = true;
	}
	
	dfs(1, 0);
	
	set<pair<int, int>> q;
	
	vector<int> res; 
	
	for (int i = 1; i <= idx; ++ i ) q.insert({sum[i], i});
	while (p -- ) {
		int o = (*q.rbegin()).first;
		int id = (*q.rbegin()).second;
		q.erase({o, id});
		
		if (o * 2 < k * (k - 1) / 2) break;
		res.push_back(id);
		for (int i = 0; i < k; ++ i )
			for (int j = i + 1; j < k; ++ j ) {
				int u = cur[i], v = cur[j];
				if (st[u][v]) sum[id] ++ ;
				else sum[id] -- ;
				
				for (int k : g[u][v]) if (k != id) {
					q.erase({sum[k], k});
					if (st[u][v]) sum[k] ++ ;
					else sum[k] -- ;
					q.insert({sum[k], k});
				}
			}
		
		q.insert({sum[id], id});
	}
	
	int cnt = 0;
	for (int i = 1; i <= n; ++ i )
		for (int j = i + 1; j <= n; ++ j ) cnt += st[i][j] == 0;
	report(cnt);
	
	for (int i : res) invert(v[i]);
}
