#include "starmap.h"
#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int maxn = 505;

int C, T, deg[maxn], e[maxn][maxn];

void init(int c, int t) {
	C = c, T = t; 
    return;
}

struct node{
	int u;
	bool operator < (const node &nd) const{
		return deg[u] > deg[nd.u];
	}
};
priority_queue<node> q;

void upd(int u, int v, int p){
	e[u][v] = e[v][u] = p;
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v){
	for(int i = 1; i <= n; i++) deg[i] = 0;
	for(int i = 1; i <= n; i++) for(int j = 1; j <= n; j++) e[i][j] = 0;
	for(int i = 0; i < m; i++) deg[u[i]]++, deg[v[i]]++, upd(u[i], v[i], 1);
	while(!q.empty()) q.pop();
	int ans = 0;
	for(int i = 1; i <= n; i++){
		int mx = n - 1;
		if((mx - deg[i]) & 1) ans += mx - 1;
		else ans += mx; 
		q.push({i});
	}
    report(ans / 2);
	while(!q.empty() && n - 1 - deg[q.top().u] > 1){
		int u = q.top().u; q.pop();
		int a = 0, b = 0;
		for(int i = 1; i <= n; i++){
			if(i == u || e[u][i]) continue;
			if(!a) a = i;
			else b = i;
		}
		invert(vector<int>{u, a});
		invert(vector<int>{u, b});
		invert(vector<int>{b, a});
		upd(u, a, 1), upd(u, b, 1);
		deg[u] += 2;
		if(e[a][b]) upd(a, b, 0), deg[u]--;
		else upd(a, b, 1), deg[u]++;		
	}
}
