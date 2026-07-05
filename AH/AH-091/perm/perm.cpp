#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+10;
int a[N],l,r,now,bn;
vector<int>ans;
int known[2][N];
bool vis[N];
void init(int c, int t) {
    return;
}
int mquery(int l,int r){
	if(known[l][r]!=-1) return known[l][r];
	else if(l==0) return known[l][r]=query(0,r-1);
		 else return known[l][r]=query(r-1,bn-1);
}
int find(int l,int r,int x,int to){
	int cnt=0,ans=(to?1:bn);
	while(l<=r){
		int mid=((l+r)>>1);
		if(mquery(to,mid)==x)
			if(!to) l=mid+1,ans=mid;
			else r=mid-1,ans=mid;
		else
			if(!to) r=mid;
			else l=mid;
		if(l+1==r||l==r) cnt++;
		if(l+1==r&&cnt==3) l++;
		if(cnt==5) break;
	}
	if(!to) return ans+1;
	else return ans-1;
}
int giva(int l,int r){
	for(int i=l;i<=r;i++)
		if(!vis[i]) return i;
}
std::vector<int> perm(int n) {
	memset(a,0,sizeof(a));
	memset(known,-1,sizeof(known));
	memset(vis,0,sizeof(vis));
	ans.clear();l=r=now=0;bn=n;
	for(int i=1;i<=n;i++) ans.push_back(1);
    a[l]=a[r]=find(1,n,now,0);now++;
    vis[a[0]]=1;
    for(;now<n;now++){
		if(mquery(0,a[r])==now) a[now]=find(a[r],n,now,0);
		else if(mquery(1,a[l])==now) a[now]=find(1,a[l],now,1);
		else a[now]=giva(a[l],a[r]);
		vis[a[now]]=1;
		if(a[now]<a[l]) l=now;
		if(a[now]>a[r]) r=now;
	}
	for(int i=0;i<n;i++) ans[a[i]-1]=i;
	return ans;
}
