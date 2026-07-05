#include "starmap.h"

void init(int c, int t) {
    return;
}
int deg[505],g[505][505];
void toggle (int x,int y) {
	if (g[x][y]) {
		g[x][y]=g[y][x]=0;
		--deg[x];
		--deg[y];
	}
	else {
		g[x][y]=g[y][x]=1;
		++deg[x];
		++deg[y];
	}
}
namespace brute {
void solve (int n,int m,int k,int p,std::vector<int> u,std::vector<int> v) {
	
}
} 
namespace trio {
void solve (int n,int m,int k,int p,std::vector<int> u,std::vector<int> v) {
	for (int i=1;i<=n;i++) {
		deg[i]=0;
    	for (int j=1;j<=n;j++) {
    		g[i][j]=0;
		}
	}
	for (int i=0;i<m;i++) toggle (u[i],v[i]);
	int ans=0;
	for (int i=1;i<=n;i++) {
		if (((n-1)^deg[i])&1) ans+=n-2;
		else ans+=n-1;
	}
	report (ans/2);
	while (1) {
		int t=0;
		for (int i=1;i<=n;i++) {
			if (deg[i]<=n-3) t=i;
		}
		if (!t) break;
		int p1=0,p2=0;
		for (int i=1;i<=n;i++) {
			if (t==i) continue;
			if (!g[t][i]) {
				if (!p1) p1=i;
				else p2=i;
			}
		}
		toggle (p1,p2);
		toggle (t,p1);
		toggle (t,p2);
		invert ({t,p1,p2});
	}
}
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    if (k==3) trio::solve (n,m,k,p,u,v);
}