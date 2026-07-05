#include "perm.h"
#include <assert.h>
#include <iostream>
void init(int c,int t){
	return;
}
std::vector<int> perm(int n){
	std::vector<int> ret;
	ret.resize(n,0);
	int LL=0,RR=n-1;
	while(LL<RR){
		int mid=(LL+RR)/2;
		if(query(0,mid))RR=mid;
		else LL=mid+1;
	}
	int nowl=LL,nowr=LL;
	for(int i=1;i<n;i++){
		//std::cerr<<i<<std::endl;
		int kr=query(0,nowr),kl=query(nowl,n-1);
		if(kl>i&&kr>i){
			for(int j=nowl;j<=nowr;j++){
				if(j!=LL&&!ret[j]){
					ret[j]=i;
					break;
				}
			}
			continue;
		}
		//std::cerr<<kl<<" "<<kr<<endl;
		if(kl>i)/*i is on the right*/{
			int uLL=nowr+1,uRR=n-1;
			while(uLL<uRR){
				int mid=(uLL+uRR)/2;
				if(query(nowl,mid)==i)uLL=mid+1;
				else uRR=mid;
			}
			ret[uLL]=i;
			nowr=uLL;
		}
		else{
			int uLL=0,uRR=nowl-1;
			while(uLL<uRR){
				int mid=(uLL+uRR+1)/2;
				if(query(mid,nowr)==i)uRR=mid-1;
				else uLL=mid;
			}
			ret[uLL]=i;
			nowl=uLL;
		}
		//std::cerr<<nowl<<" "<<nowr<<std::endl;
	}
	return ret;
}
