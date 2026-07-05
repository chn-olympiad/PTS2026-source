#include "perm.h"
int to[30005],ts[30005];
void init(int c, int t) {
	return ;
}
std::vector<int> perm(int n) { 
	std::vector<int> q;
	to[0]=n;
	int l=1,r=n;
	while(l<r){
		int mid=(l+r)/2;
		if(query(0,mid-1)!=0) r=mid;
		else l=mid+1;
	}
	to[l]=to[0]; to[0]=l; ts[l]=0;
	for(int i=1;i<n;i++){
	    int l=1,r=to[0]-1,pd=0;
	    while(l<r){
    		int mid=(l+r+1)/2;
	    	if(query(mid-1,to[0]-1)!=i) l=mid,pd=1;
	    	else r=mid-1;
    	}
    	if(pd==1||(l==r&&query(l-1,to[0]-1)!=i)){ 
    	    to[l]=to[0]; to[0]=l; ts[l]=i;
		}
	    for(int j=to[0];j<n&&pd!=1;j=to[j]){
	        l=j+1,r=to[j]-1;
	        while(l<r){
        		int mid=(l+r)/2;
	        	if(query(j-1,mid-1)!=i) r=mid,pd=1;
	        	else l=mid+1;
          	}
        	if(pd==1||(l==r&&query(j-1,l-1)!=i)){ 
        	    to[l]=to[j]; to[j]=l; ts[l]=i;
	    	}
		}
	}
	for(int i=1;i<=n;i++){
	    q[i]=ts[i]-1;
	}
    return q;
}
