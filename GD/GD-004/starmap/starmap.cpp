#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;

#define vi vector<int>
#define rep(i,l,r) for(int i=l;i<=r;++i)
#define per(i,r,l) for(int i=r;i>=l;--i)

const int N = 510;

int ps_c, ps[2*N*N];
int c, n, p[N], deg[N], ed[N][N]; 

void init(int c, int t) {
	return;
}

void dfs(int u, int dep=0) {
//	cout << u << " " << dep << " " << n << "\n";
//	int c=0;
//	rep(i,1,n) rep(j,1,n) c+=ed[i][j];
//	cout << c << "\n";
	rep(i,1,n) {
//		if (dep==25880) cout << u << " " << dep << "\n";
		if(ed[u][i] && u!=i) {
			ed[u][i]=ed[i][u]=0; dfs(i, dep+1); 
		}
	}
	ps[++ps_c]=u; 
}

void starmap(int N, int m, int k, int P, vi u, vi v) {
	n=N;
	rep(i,1,n) deg[i]=0;
	rep(i,1,n) rep(j,1,n) ed[i][j]=1; 
	rep(i,0,m-1) {
		int U=u[i], V=v[i];
		deg[U]++; deg[V]++;
		ed[U][V] ^= 1;
		ed[V][U] ^= 1; 
	}
	rep(i,1,n) deg[i]=n-1-deg[i];
	c=0;
	rep(i,1,n) if(deg[i] & 1) p[++c]=i;
	 
	for(int i=1;i<=c;i+=2)
		ed[p[i]][p[i+1]] ^= 1, ed[p[i+1]][p[i]] ^= 1;
//	rep(i,1,n)
//		rep(j,i+1,n)
//			if(ed[i][j]) cout << i << " " << j << "\n";
	ps_c=0;
	dfs(1); 
//	rep(i,1,ps_c) cout << ps[i] << " "; 
	report(n*(n-1)/2-c/2);
	invert({ps[1], ps[2], ps[3]});
	rep(i,3,ps_c-2)
		if(ps[i+1]!=ps[1]) {
			invert({ps[i], ps[i+1], ps[1]});
		} else invert({ps[i+1], ps[i+2], ps[i+3]}), i+=2; 
}

