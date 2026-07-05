#include "starmap.h"
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    std::vector<int> a[3010];
	for(int i=0;i<m;i++){
		a[u[i]].push_back(v[i]);
		a[v[i]].push_back(u[i]);
	}
    report(n*(n-1)/2);
    
}
