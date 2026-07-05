#include"perm.h"
int C=0;
void init(int c,int t){
	C=c;
	return ;
}
std::vector<int>ans;
std::vector<int> perm(int n){
	for(int i=0;i<n;i++) ans.push_back(0);
	if(C==9||C==10){
		int prE=1,cnt=0,lst=1;
		for(int i=1;i<n;i++){
			cnt=query(0,i);
			if(cnt>prE){
				ans[i]=prE;
				prE++;
				for(int j=lst;j<i&&prE<cnt;j++){
					if(ans[j]==0){
						ans[j]=prE;
						lst=j;
						prE++;
					}
				}
			}
		}
		return ans;
	}
}
