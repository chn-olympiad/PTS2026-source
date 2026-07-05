#include <bits/stdc++.h>
#include "starmap.h"

using namespace std;

const int N = 510, M = 2e5 + 10;
bool b[N][N]; int a[N], c[N], mxans, mxp;
vector<int> g[N];

void init(int c, int t){
	return;
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v){
	for(int i = 1; i <= n; i++){
		c[i] = i;
		for(int j = 1; j <= n; j++) b[i][j] = 0;
	}
	for(int i = 0; i < m; i++){
		b[u[i]][v[i]] = b[v[i]][u[i]] = 1;
	}
	mxans = 0; a[0] = m;
	for(int i = 1; i <= p; i++){
		for(int j = 1; j <= k; j++){
			swap(c[j], c[rand() % n + 1]);
		}
		g[i].clear();
		for(int j = 1; j <= k; j++){
			g[i].push_back(c[j]);
		}
		a[i] = a[i-1];
		for(int p1 = 0; p1 < k; p1++){
			for(int p2 = p1+1; p2 < k; p2++){
				a[i] -= b[g[i][p1]][g[i][p2]];
				b[g[i][p1]][g[i][p2]] ^= 1;
				b[g[i][p2]][g[i][p1]] ^= 1;
				a[i] += b[g[i][p1]][g[i][p2]];
			}
		}
	}
	for(int i = 0; i <= p; i++){
		if(a[i] > mxans){
			mxans = a[i];
			mxp = i;
		}
	}
	report(mxans);
	for(int i = 1; i <= mxp; i++){
		invert(g[i]);
	}
}
