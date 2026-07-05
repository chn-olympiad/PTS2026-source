#include "perm.h"
void init(int c,int t){
	return ;
}

std::vector<int> perm(int n){
	std::vector<int> ans(n);
	for(int i=0;i<n;i++){
		ans[i]=i;
	}
	return ans;
}
