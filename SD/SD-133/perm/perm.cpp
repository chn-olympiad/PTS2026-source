#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int cas,T;
void init(int c,int t){
	cas=c;
	T=t;
	return;
}
int q[1010][1010];
int n;
int vis[1010];
int find(vector<int> x,int l,int r){
	memset(vis,0,sizeof vis);
	for (int i=l; i<=r; i++){
		vis[x[i]]=true;
	}
	for (int i=0; ; i++){
		if (!vis[i]) return i;
	}
	return -1;
}
bool check(vector<int> x){
	for (int l=0; l<n; l++){
		for (int r=l+1; r<n; r++){
			int c=find(x,l,r);
			if (c!=q[l][r]) return false;
		}
	}
	return true;
}
vector<int> perm(int n){
	::n=n;
	vector<int> ans(n);
	for (int i=0; i<n; i++) ans[i]=i;
	for (int l=0; l<n; l++){
		for (int r=l+1; r<n; r++){
			q[l][r]=q[r][l]=query(l,r);
		}
	}
	do{
		bool ret=check(ans);
		if (ret){
			return ans;
		}
	}while (next_permutation(ans.begin(),ans.end()));
	return ans;
}
