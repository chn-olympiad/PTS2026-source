#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
std::vector<int> ans; 
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	ans.clear();
	for(int i=1;i<=n;i++){
		ans.push_back(-1);
	}
    if(n<=100){
    	int l,r,nxt;
    	for(int i=0;i<n;i++){
    		if(query(i,i)==1){
    			ans[i]=0;
    			l=r=i;
    			nxt=1;
			} 
		}
		for(int i=1;i<n;i++){
			for(int j=l-1;j>=0;j--){
				int o=query(j,r);
				if(o>nxt){
					int k=j;
    			    while(nxt<o){
    			    	while(ans[k]!=-1){
    			    		k++; 
						} 
    			    	ans[k]=nxt;
						nxt++;
					}
					l=j;
			    }
			}
			for(int j=r+1;j<n;j++){
				int o=query(l,j);
				if(o>nxt){
    			    int k=j;
    			    while(nxt<o){
    			    	while(ans[k]!=-1){
    			    		k--; 
						} 
    			    	ans[k]=nxt;
    			    	nxt++;
					}
					r=j;
			    }
			}
		}
		for(int i=0;i<n;i++){
			if(ans[i]==-1){
				ans[i]=nxt;
				nxt++;
			}
		}	
	}else{
		int nxt=1;
		if(query(0,0)==1){
			ans[0]=0;
			for(int i=1;i<n;i++){
				int o=query(0,i);
				if(o>nxt){
					int k=i;
					while(nxt<o){
						while(ans[k]!=-1){
    			    		k--; 
						} 
    			    	ans[k]=nxt;
    			    	nxt++;
    			    	k--;
					}
				}
			}
		}else{
			ans[n-1]=0;
			for(int i=n-2;i>=0;i--){
				int o=query(i,n-1);
				if(o>nxt){
					int k=i;
					while(nxt<o){
						while(ans[k]!=-1){
    			    		k++; 
						} 
    			    	ans[k]=nxt;
    			    	nxt++;
    			    	k++;
					}
				}
			}
		}
		for(int i=0;i<n;i++){
			if(ans[i]==-1){
				ans[i]=nxt;
				nxt++;
			}
		}
	}
    return ans;
}
/*
0 1
10
1 9 6 2 0 3 4 5 8 7 
*/ 

