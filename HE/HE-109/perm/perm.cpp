#include "perm.h"

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    int l=1,r=n-1,now=-1,la=-1;
    int ans[30005];
    while(l<=r){
    	now=query(l,r);
    	if(now==la){
    		break;
		}else{
			ans[l-1]=now;
		}
		la=now;
		l++;
	}
	l=0,r=n-2;
	la=-1;
	while(l<=r){
		now=query(l,r);
		if(now==la){
			break;
		}else{
			ans[r+1]=now;
		}
		la=now;
		r--;
	}
	std::vector<int> anss(n);
	for(int i=0;i<=n-1;i++){
		anss[i]=ans[i];
	}
	return anss;
}
