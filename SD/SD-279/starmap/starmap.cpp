#include "starmap.h"

void init(int c, int t) {
    return;
}
int kk[1005][1005];
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    	if(k==2) {
    		report(n*(n-1)/2);
    		for(int i=0; i<(int)u.size(); i++) {
    			if(u[i]>v[i]) std::swap(u[i], v[i]);
    			kk[u[i]][v[i]]=1;
			}
			for(int i=1; i<n; i++) {
				for(int j=i+1; j<=n; j++) {
					if(!kk[i][j]) invert(std::vector<int>{i, j});
				}
			}
			
		}
//    report(6);
//    invert(std::vector<int>{1, 3});
//    invert(std::vector<int>{1, 4});
//    invert(std::vector<int>{2, 4});
//    invert(std::vector<int>{3, 4});
}
