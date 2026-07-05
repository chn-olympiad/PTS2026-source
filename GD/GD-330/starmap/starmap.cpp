#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N = 507;
int upp, vis[N][N], s;
vector<int> v;
void init(int c, int t){
	return;
}

void dfs(int u){
	if(u > upp) return;
	
}
vector<int> g[N];
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v){
	for(int i = 0; i < int(u.size()); i ++){
		g[u[i]].push_back(v[i]);
		g[v[i]].push_back(u[i]);
	}
	for(int i = 1; i <= n; i ++){
		for(int i = 1; i <= n; i ++) vis[i][i] = 1;
	}
	upp = p;
	dfs(1);
}

