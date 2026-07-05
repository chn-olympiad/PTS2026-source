#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c,int t){return;}
std::vector<int>perm(int n) {
	vector<int>ans,lim;vector<bool>book;
	ans.resize(n);lim.resize(n);book.resize(n);
	for(int i=0;i<n;i++)book[i]=false;
	for(int i=0;i<n;i++)lim[i]=ans[i]=-1;int poszero=n-1;
	for(int i=1,las=n;i<n;i++) {
		int res=query(i,n-1);
		if(res==las)
			lim[i-1]=max(lim[i-1],las);
		else {
			ans[i-1]=las=res;
			if(res==0){poszero=i-1;break;}
		}
	}
	for(int i=n-2,las=n;i>=poszero;i--) {
		int res=query(0,i);
		if(res==las)
			lim[i+1]=max(lim[i+1],las);
		else {
			ans[i+1]=las=res;assert(res!=0);
		}
	}
	for(int i=0;i<n;i++)
		if(ans[i]!=-1)book[ans[i]]=true;
	for(int l=0,r=n-1,i=n-1;l<poszero||r>poszero;) {
		for(;l<poszero&&ans[l]>=0;l++);
		for(;r>poszero&&ans[r]>=0;r--);
		for(;i>=0&&book[i];i--);
		if(l>=poszero&&r<=poszero)break;
		if(l<poszero&&(r==poszero||lim[l]>lim[r])) {
			assert(i>lim[l]);ans[l]=i;book[i]=true;
		}
		else {
			assert(i>lim[r]);ans[r]=i;book[i]=true;
		}
	}
	return ans;
}
