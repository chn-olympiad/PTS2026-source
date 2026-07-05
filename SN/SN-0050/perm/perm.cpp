#include "perm.h"

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	std::vector<int> ans;
	std::vector<std::vector<int> > a;
	std::vector<bool> x;
	for(int i=1;i<=n;i++){
		ans.push_back(-1);
		x.push_back(false);
		std::vector<int> pls;
		for(int j=i;j<=n;j++){
			int p=query(i,j);
			pls.push_back(p);
		}
		a.push_back(pls);
	}
	for(int l=0;l<n;l++){
		for(int ra=0;ra<n-l;ra++){
			int r=l+ra;
			if(l==r&&a[l][ra]==1)ans[l]=0,x[0]=true;
			if(l==r)continue;
			if(l!=n-1&&a[l+1][ra]!=a[l][ra]){
				if(!x[a[l+1][ra]-1])ans[l]=a[l+1][ra]-1,x[a[l+1][ra]-1]=true;
			}
		}
	}
    return ans;
}
