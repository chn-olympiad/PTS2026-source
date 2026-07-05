#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c,int t){
	//freopen("perm.in","r",stdin);
	//freopen("perm.out","w",stdout);
	return;
}
vector<int> perm(int n){
	int k=1;
	int l=0,r=n-1;
	vector<int> ans(n);
	while(l<r){
		int mid=(l+r)>>1;
		int o=query(l,mid);
		if(o!=0) r=mid;
		else l=mid+1;
	}
	ans[r]=-1;
	while(k<=n-1&&(l!=0||r!=n-1)){
		int v=query(l,r);
		if(v>k){
			int i=l+1;
			while(k<v){
				i++;
				if(!ans[i]) ans[i]=k,k++;
			}
			continue;
		}		
		int o=query(0,r);
		if(o>k){
			/*
			l--;
			v=query(l,r);
			while(v<=k){
				l--;
				v=query(l,r);
			}
			ans[l]=k,k++;
			*/
			int ll=0,rr=l-1;
			while(ll<rr){
				int mid=(ll+rr+1)>>1;
				int o=query(mid,r);
				if(o>k) ll=mid;
				else rr=mid-1;
			} 
			ans[ll]=k,k++;
			l=ll;
		}
		else{
			/*
			r++;
			v=query(l,r);
			while(v<=k){
				r++;
				v=query(l,r);
			}
			ans[r]=k,k++;
			*/
			int ll=r+1,rr=n-1;
			while(ll<rr){
				int mid=(ll+rr-1)>>1;
				int o=query(l,mid);
				if(o>k) rr=mid;
				else ll=mid+1;
			}
			ans[rr]=k,k++;
			r=rr;
		}
	}
	for(int i=0;i<n;i++){
		if(!ans[i]) ans[i]=k++;
		if(ans[i]==-1) ans[i]=0;
	}
	
	return ans;
}
