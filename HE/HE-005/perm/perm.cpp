#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int maxn=3e4+3;

void init(int c,int t){
	return;
}
vector<int> perm(int n){
	int ans[maxn];
	memset(ans,0,sizeof(ans));
	int l,r;
	for(int i=0;i<n;i++){
		if(query(i,i)==1){
			l=r=i;
			ans[i]=1;
			break;
		}
	}
	for(int i=2;i<=n;i++){
		if(query(l,r)>=i){
			for(int j=l+1;j<r;j++){
				if(!ans[j]){
					ans[j]=i;
					break;
				}
			}
			continue;
		}
		int ll=l,rr=r;
		if(query(l,n-1)<=i){
			ll=0,rr=l-1;
			while(query((ll+rr)/2,(ll+rr)/2)!=i){
				int mid=(ll+l)/2;
				if(query(mid,r)<=i){
					rr=mid-1;
				}
				else ll=mid+1;
			}
			l=(ll+rr)/2;
			ans[l]=i;
		}
		else{
			ll=r+1,rr=n-1;
			while(query((ll+rr)/2,(ll+rr)/2)!=i){
				int mid=(ll+l)/2;
				if(query(l,mid)<=i){
					ll=mid+1;
				}
				else rr=mid-1;
			}
			r=(ll+rr)/2;
			ans[r]=i;
		}
	}
	for(int i=0;i<n;i++)cout<<ans[i];
	vector<int>res;
	res.clear();
	for(int i=0;i<n;i++)res.push_back(ans[i]-1);
	return res;
}
