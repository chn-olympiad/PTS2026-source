#include "starmap.h"
#include <cstdio>
#include <iostream>
#include <algorithm>
#include <vector>
bool g[505][505];
void add(int u, int v) {
	g[u][v]^=1, g[v][u]^=1;
}
void init(int c, int t) {
	return ;
}
void starmap(int n, int m, int k, int p, std :: vector<int> u, std :: vector<int> v) {
	for(ui i=1; i<=n; ++i)
		for(ui j=1; j<=n; ++j)
			g[i][j]=false;
	for(ui i=0; i<m; ++i) {
		add(u[i], v[i]);
		add(v[i], u[i]);
	}
	if(k==2) {
		report(n*(n-1));
		for(ui i=1; i<=n; ++i) {
			for(ui j=1; j<=n; ++j)
				if(i!=j&&!g[i][j]) {
					invert(std :: vector<int> { i, j } );
					g[i][j]=g[j][i]=true;
				}
		}
		return ;
	}
	ui kk=0;
	for(ui i=1; i<k; ++i)
		kk+=i;
	report(((n*(n-1)>>1)-m)/kk*kk);
	
}
