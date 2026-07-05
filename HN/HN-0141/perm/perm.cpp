#include "perm.h"
const int N=30010;
int ans[N],C;
void init(int c,int t){
	C=c;
	return;
}
std::vector<int> perm(int n) {
	for(int i=0;i<=n;i++){
		ans[i]=-1;
	}
	if(C==9||C==10){
		int head=0;
		ans[head++]=0;
		int lst=1;
	    for(int i=1;i<n;i++){
	    	int k=query(0,i);
	    	if(k!=lst){
	    		ans[i]=lst;
	    		for(int j=lst+1;j<k;j++){
	    			while(ans[head]!=-1) head++;
	    			ans[head]=j;
	    		}
	    		lst=k;
	    	}
	    }
	    std::vector<int>q;
	    for(int i=0;i<n;i++){
			q.push_back(ans[i]);
		}
	    return q;
	}
}
