#include "starmap.h"
void init(int c,int t){
    return;
}
vector<long long> vv[100005];
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
	for(int i=1;i<=n;i++){
		vv[i].clear();
	}
	for(int i=1;i<=m;i++){
		vv[u[i-1]].push_back(v[i-1]);
		vv[v[i-1]].push_back(u[i-1]);
	}
    report(n*(n-1)/2);
}
