#include<bits/stdc++.h>
#include "perm.h"
int op,q,n,dp[100005],ll,rr,l,r;
std::vector<int> ans;
void init(int c, int t) {
	op=c;
	q=t;
    return;
}
int dfs(int l,int r,int i){
	if(l==r){
		ans[l-1]=0;
		return l;
	}
	int mid=l+r>>1;
	dp[i+1]=query(l-1,mid-1);
	if(dp[i+1]>=1){
		return dfs(l,mid,i+1);
	}
	else return dfs(mid+1,r,i+1);
}
std::vector<int> perm(int n) {
	while(ans.size()) ans.pop_back();
	for(int i=1;i<=n;i++) ans.push_back(-1);
    l=r=ll=rr=dfs(1,n,1);
    int tty= -1;
    for(int i=1;i<n;){
    	if(tty<=i)tty=query(ll-1,n-1);
    	if(tty>i){
    		int u=0;
    		while(u<=i){
    			rr+=2;
    			if(rr>n) break;
    			u=query(ll-1,rr-1);
			}
			int tuyih=query(ll-1,rr-2);
			if(rr>n){
				rr--;
				u=tty;
			}else if(tuyih>i) {
				rr--;
				u=tuyih;
			}
			ans[rr-1]=i;
			for(i=i+1;i<u;i++){
				bool k=1;
				while(l>=ll){
					if(ans[l-1]== -1) {
						ans[l-1]=i;k=0;
						break;
					}
					l--;
				}
				if(k){
					while(r<=rr){
						if(ans[r-1]== -1) {
							ans[r-1]=i;
							break;
						}
						r++;
					}
				}
			}
		}
		else{
    		int u=0;
    		while(u<=i){
    			ll-=2;
    			if(ll<=0) break;
    			u=query(ll-1,rr-1);
			}
			if(ll<=0){
				ll=1;
    			u=query(0,rr-1);
			}
			else{
				int tuyih=query(ll,rr-1);
				if(tuyih>i) {
					ll++;
					u=tuyih;
				}
			}
			ans[ll-1]=i;
			for(i=i+1;i<u;i++){
				bool k=1;
				while(l>=ll){
					if(ans[l-1]== -1) {
						ans[l-1]=i;k=0;
						break;
					}
					l--;
				}
				if(k){
					while(r<=rr){
						if(ans[r-1]== -1) {
							ans[r-1]=i;
							break;
						}
						r++;
					}
				}
			}
		}
	}
    return ans;
}