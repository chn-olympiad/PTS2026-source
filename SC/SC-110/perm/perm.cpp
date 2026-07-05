#include "perm.h"
#include<algorithm>
int qry[15][15], vis1[15], b[15];
void init(int c, int t) {
	return;
}
bool chk(int n){
	for(int i=0;i<n;i++){
		for(int j=i;j<n;j++){
			for(int k=i;k<=j;k++){
				vis1[b[k]]=1;
			}
			int mex = n;
			for(int k=0;k<n;k++){
				if(vis1[k]==0) mex = std::min(mex,k);
				vis1[k]=0;
			}
			if(mex!=qry[i][j]) return 0;
		}
	}
	return 1;
}
std::vector<int> perm(int n) {
	for(int i=0;i<n;i++){
		for(int j=i;j<n;j++){
			qry[i][j] = query(i,j);
		}
	}
	for(int i=0;i<n;i++) b[i] = i;
	std::vector<int>ans(n);
	do{
		if(chk(n)) {
			for(int i=0;i<n;i++) ans[i] = b[i];
			return ans;
		}
	}while(std::next_permutation(b,b+n));
	return ans;
}