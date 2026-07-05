#include "perm.h"
#include <bits/stdc++.h>
int cccc=0;
void init(int c, int t) {
    cccc=c;
	return;
}
int kkd[3010][3010];
const int N=2e5+10;
std::map<int,int> vt[N];
std::map<int,int> mp;
std::vector<int> perm2(int n) {
//    int l=0,r=n-1;
//    while(l<r){
//    	int mid=(l+r)>>1;
//    	if(query())
//	}
	std::vector<int> ans(n,-1);
	//设第一位为0
	ans[0]=0;
	mp.clear();
	mp[0]=1;
	 for(int i=0;i<=n;i++) vt[i].clear();
	 int nowe=1;
	 for(int i=1;i<=n-1;i++){
	 	int p=query(0,i);
	 	if(p!=nowe){
	 		ans[i]=nowe;
	 		mp[nowe]=1;

	 		for(int j=1;j<=i-1;j++){
	 			vt[j][nowe]=1;
			}
			for(int j=1;j<=i-1;j++){
	 			vt[j][p]=1;
			}
			nowe=p;
		}
	 }
	 for(int i=1;i<=n;i++){
	 	int last=0;
		if(ans[i]==-1)for(int j=1;j<=n;j++){
			if(!mp[j]&&!vt[i][j]){
				ans[i]=j;
				mp[j]=1;
				break;
			}
		}
	 }
	return ans;
}

std::vector<int> perm(int n) {
	if(cccc==9||cccc==10){
		return perm2(n);
	}
	//std::cout <<n<<std::endl;
	std::vector<int> ac(n);
	for(int i=0;i<n;i++){
		for(int j=i;j<n;j++){
			kkd[i][j]=query(i,j);
		}
	}
	std::vector<int> s(n+1);
	for(int i=0;i<n;i++) ac[i]=i;
	do{
		for(int i=0;i<n;i++){
			for(int j=i;j<n;j++){
				//std::cout <<i<<" "<<j<<std::endl;
				//for(auto i:ac) std::cout <<i<<" ";
				//td::cout <<std::endl;
				for(int k=0;k<=n;k++) s[k]=0;
				int cnt=0;
				for(int k=i;k<=j;k++) s[ac[k]]=1;
				for(int k=0;k<=n;k++){
					if(!s[k]){
						cnt=k;
						break;
					}
				}
				//std::cout <<cnt<<std::endl;
				if(cnt!=kkd[i][j]) goto endcc;
			}
		}
		break;
		endcc:
			continue;
	}while(std::next_permutation(ac.begin(),ac.end()));
	return ac;
}
