#include<bits/stdc++.h>
#include "perm.h"
void init(int c, int t) {
    return;
}
int a[15][15],cnt[15];
bool f=false,vis[15];
std::vector<int> ans(15),ls(15);
bool check(int n){
	for(int i=0;i<n;i++){
		for(int j=0;j<=n;j++) cnt[j]=0;
		int ind=0;
		for(int j=i;j<n;j++){
			cnt[ls[j]]++;
			while(cnt[ind]) ind++;
			if(a[i][j]!=ind) return false;
		}
	}
	return true;
}
void dfs(int now,int n){
	if(f) return;
	if(now>=n){
		if(check(n)){
			ans=ls;
			f=true;
		}
		return;
	}
	if(ans[now]!=-1){
		ls[now]=ans[now];
		dfs(now+1,n);
	}
	else{
		for(int i=0;i<n;i++){
			if(vis[i]) continue;
			ls[now]=i;
			vis[i]=true;
			dfs(now+1,n);
			vis[i]=false;
		}
	}
}
std::vector<int> perm(int n){
	std::vector<int> hi(n);
	if(n<=10){//n! 15pts
		for(int i=0;i<n;i++){
			ans[i]=-1;
			vis[i]=false;
			for(int j=i;j<n;j++){
				a[i][j]=query(i,j);
			}
		}
		for(int i=0;i<n;i++){
			if(a[i][i]==1) ans[i]=0;
		}
		for(int len=2;len<=n;len++){
			for(int l=0;l+len<=n;l++){
				int r=l+len-1;
				if(a[l][r]!=a[l+1][r]) ans[l]=a[l+1][r];
				if(a[l][r]!=a[l][r-1]) ans[r]=a[l][r-1];
			}
		}
		for(int i=0;i<n;i++){
			if(ans[i]!=-1) vis[ans[i]]=true;
		}
		f=false;
		dfs(0,n);
		for(int i=0;i<n;i++) hi[i]=ans[i]/*,printf("%d ",hi[i])*/;
//		printf("\n");
	}
	return hi;
}
