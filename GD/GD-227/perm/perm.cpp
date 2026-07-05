#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
#define psb push_back
const int N=1e6+10;
int p,t,st[N],pre[N],suf[N],ans[N];
void init(int c,int t){
	
}
std::vector<int>perm(int n){
	pre[n]=suf[1]=n-1,p=n,t=0;
	for(int i=n-1;i;--i){
		pre[i]=query(0,i-1)-1;
		if(pre[i]<0) break;
		p=i;
	}
	for(int i=2;i<=p;++i){
		suf[i]=query(i-1,n-1)-1;
		if(suf[i]<0) break;
	}
	ans[p]=0;
	for(int l=p,r=p,k=0;l>1||r<n;){
		if(pre[r]>suf[l]){
			--l;
			while(suf[l]<=k) st[++t]=l,--l;
			for(int i=k+2;i<=min(suf[l],pre[r]);++i) ans[st[t]]=i,--t;
			ans[l]=k+1,k=min(suf[l],pre[r]);
		}
		else{
			++r;
			while(pre[r]<=k) st[++t]=r,++r;
			for(int i=k+2;i<=min(suf[l],pre[r]);++i) ans[st[t]]=i,--t;
			ans[r]=k+1,k=min(suf[l],pre[r]);
		}
	}
	vector<int>v;
	for(int i=1;i<=n;++i) v.psb(ans[i]);
	return v;
}
