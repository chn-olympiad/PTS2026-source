#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
vector<int> perm(int n) {
    bool vis[30010];
    memset(vis,false,sizeof(vis));
    vector<int> q(n);
    int k;
    for(int i=0;i<n;i++){
    	if(query(i,i)==1){
    		k=i;
    		break;
		}
	}
    int l=0,r=n-1;
    int x;
    if(k<n/2){
    while(l<=r){
		x=query(0,r-1);
    	for(int i=x;i<n;i++){
    		if(!vis[i]){
    			vis[i]=1;
    			q[r]=i;
    			break;
			}
		}
    	x=query(l+1,n-1);  
    	for(int i=x;i<n;i++){
    		if(!vis[i]){
    			vis[i]=1;
    			q[l]=i;
    			break;
			}
		}
		l++,r--;
	}
	}	
	else{
		 while(l<=r){
		 x=query(l+1,n-1);  
    	for(int i=x;i<n;i++){
    		if(!vis[i]){
    			vis[i]=1;
    			q[l]=i;
    			break;
			}
		}
		x=query(0,r-1);
    	for(int i=x;i<n;i++){
    		if(!vis[i]){
    			vis[i]=1;
    			q[r]=i;
    			break;
			}
		}
    	
		l++,r--;
	}
	}
	return q;
}
