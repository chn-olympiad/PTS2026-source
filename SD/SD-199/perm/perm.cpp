#include "perm.h"

void init(int c, int t) {
	return;
}
std::vector<int> perm(int n) {
	std::vector<int> ans;
	for(int i = 0; i<2*n; i++) ans.push_back(0);
	int l,r,p;
	for(int i = 0; i<n; i++) {
		if(i==0) {
			for(int j = 0; j<n; j++) {
				int res = query(j,j);
				if(res) {
					ans[j] = 0;
					l = r = p = j;
					break;
				}
			}
		} else {
			int res = query(l,r);
			if(res!=i) {
				for(int j = l; j<=r; j++) {
					if(ans[j]==0&&j!=p) {
						ans[j] = i;
						break;
					}
				}
			} else {
				for(int j = 0; j<l; j++) {
					int res = query(j,r);
					if(res){
						ans[j] = i;
						l = j;
						break;
					}
				}
				for(int j = r+1; j<n; j++) {
					int res = query(l,j);
					if(res) {
						ans[j] = i;
						r = j;
						break;
					}
				}
			}
		}
	}
	return ans;
}
