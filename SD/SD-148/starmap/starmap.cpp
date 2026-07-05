#include "starmap.h"

void init(int c, int t) {
    return;
}
vector<int>e[500050];
int c[505][505];
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    for(int i=1;i<=n;i++)e[i].clear();
    for(int i=0;i<m;i++){
    	e[u[i]].push_back(v[i]);
		e[v[i]].push_back(u[i]);
		c[u[i]][v[i]]=c[v[i]][u[i]]=1;
	}
	report(n*(n-1)/2);
}
