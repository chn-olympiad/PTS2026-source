#include<bits/stdc++.h>
#include"perm.h"
int const N=3e4+1;
void init(int c,int T){
	return;
}
//*的这玩意咋搞啊
std::vector<int> perm(int n){
	std::vector<int> ans;
	if(n<=10){
		int mex_[11][11];
		for(int i=1;i<=n;++i){
			for(int j=i;j<=n;++j){
				mex_[i][j]=query(i,j);
			}
		}
		for(int i=1;i<=n;++i){
			ans.emplace_back(i);
		}
		bool flag;
		while(!flag){
			flag=1;
			for(int i=1;i<=n;++i){
				for(int j=1;j<=n;++j){
					int cnt=0;
					for(int k=i;k<=j;++k){
						if(ans[k-1]<=mex_[i][j]){
							++cnt;
						}
					}
					if(cnt!=mex_[i][j]-1){
						flag=0;
						break;
					}
				}
				if(!flag){
					break;
				}
			}
			if(!flag){
				std::next_permutation(ans.begin(),ans.end());
			}
		}
	}
	return ans;
}