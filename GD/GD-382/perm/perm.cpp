#include "perm.h"

void init(int c, int t) {
    return;
}
std::vector<int>perm(int n) {
	int l=0,r=n-1,lst=n-1,L=1,R=n-2;
	int a=query(1,n-1),b=query(0,n-2);
	std::vector<int>ret(n),bz(n);
	ret[0]=a,ret[n-1]=b,bz[a]=bz[b]=1;
	for(int i = 3;i<=n;i++){
		if(ret[l]>ret[r]){
			int v=query(L+1,r);
			if(v==ret[l]){
				while(bz[lst])lst--;
				bz[lst]=1,ret[L]=lst;
			}
			else{
				bz[v]=1,ret[L]=v,l=L;
			}
			L++;
		}
		else{
			int v=query(l,R-1);
			if(v==ret[r]){
				while(bz[lst])lst--;
				bz[lst]=1,ret[R]=lst;
			}
			else{
				bz[v]=1,ret[R]=v,r=R;
			}
			R--;
		}
	}
	return ret;
}//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
