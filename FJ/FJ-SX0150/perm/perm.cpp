#include<bits/stdc++.h>
#include "perm.h"

using namespace std;

unordered_map<int,int>vis[30005];
int flag[30005],Now,ans[30005];
int query(int l,int r);
int ask(int l,int r,int n) {
	if(vis[l].count(r)) return vis[l][r];
	if(l-1>=0&&ans[l-1]!=-1&&vis[l-1].count(r)) return vis[l][r]=min(vis[l-1][r],ans[l-1]);
	if(r+1<n&&ans[r+1]!=-1&&vis[l].count(r+1)) return vis[l][r]=min(vis[l][r+1],ans[r+1]);
	return vis[l][r]=query(l,r);
}
int Find() {
	while(Now>=0&&flag[Now]==0) Now--;
	return Now;
}
void init(int c,int t) {

}
std::vector<int>perm(int n) {
	set<int>S;
	std::vector<int>Ans;
	for(int i=0;i<n;i++) vis[i].clear(),flag[i]=1;
	vis[0][n-1]=n,Now=n-1;
	for(int i=0;i<n;i++) ans[i]=-1;
	int l=0,r=n-1;
	while(l<r) {
		int now=ask(l,r,n),L=ask(l+1,r,n),R=ask(l,r-1,n);
		if(L>R) {
			if(ans[r]==-1&&R!=now) ans[r]=R,flag[ans[r]]=0;
			if(ans[l]==-1) {
				if(L!=now) ans[l]=L,flag[ans[l]]=0;
				else ans[l]=Find(),flag[ans[l]]=0;
			}
			l++;
		}
		else {
			if(ans[l]==-1&&L!=now) ans[l]=L,flag[ans[l]]=0;
			if(ans[r]==-1) {
				if(R!=now) ans[r]=R,flag[ans[r]]=0;
				else ans[r]=Find(),flag[ans[r]]=0;
			}
			r--;
		}
	}
	for(int i=0;i<n;i++) Ans.push_back(ans[i]);
	return Ans;
}