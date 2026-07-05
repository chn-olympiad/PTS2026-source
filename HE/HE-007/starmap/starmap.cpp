#include "starmap.h"
void init(int c, int t) {
	freopen("starmap.in","r",stdin);
	freopen("starmap.out","w",stdout);
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    report(n*(n-1)/2);
    for(int i=1;i<=n;i++){
    	for(int j=1;j<i;j++){
    		invert(std::vector<int>{j, i});
		}
	}
}
