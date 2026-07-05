#include "perm.h"
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	int a[60005],b[60005],f[60005];
	int L=1,R=n-2,cnt=0,cnt1=0;
	std::vector<int> A;
	a[0]=query(1,n-1);
	b[a[0]]++;
	a[n-1]=query(0,n-2);
	b[a[n-1]]++;
	//return std::vector<int>{4, 2, 5, 3, 0, 1};
	while(L<=R){
		int k=query(L+1,n-1);
		if(k!=a[L-1]){
			a[L]=k;
			b[k]++;
			L++;
		}
		else{
			int K=query(0,R-1);
			if(K!=a[R+1]){
				a[R]=K;
				b[K]++;
				R--;
			}
			else{
				break;
			}
		}
	}
	for(int i=n-1;i>=0;i--){
		if(b[i]==0){
			f[++cnt]=i;
		} 
	}
	if(cnt!=0){
	for(int i=0;i<=n-1;i++){
		if(a[i]==0){
			a[i]=f[cnt--];
		}
	}
	}
	for(int i=0;i<=n-1;i++){
		A.push_back(a[i]);
	}
    return A;
}
