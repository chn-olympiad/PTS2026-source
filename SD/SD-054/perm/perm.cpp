#include "perm.h"
#include<bits/stdc++.h> 
using namespace std;
const int N=30005;
int cas,T; 
void init(int c, int t) {
	cas=c;
    return;
}
int pos[N],q[N];
int getr(int l,int r,int x){
	int ans=-1;
	int L=l;
	while(l<=r){
		int mid=(l+r)>>1;
		if(query(L,mid)>x){
			ans=mid;
			r=mid-1;
		}
		else l=mid+1;
	}
	return ans;
} 
int getl(int l,int r,int x){
	int ans=-1;
	int R=r;
	while(l<=r){
		int mid=(l+r)>>1;
		if(query(mid,R)>x){
			ans=mid;
			l=mid+1;
		}
		else r=mid-1;
	}
	return ans;
}
int tag[N],ll[N],fa[N];
int findd(int now){
	if(fa[now]==now)return now;
	return fa[now]=findd(fa[now]);
}
void vnion(int u,int v){
	u=findd(u);v=findd(v);
	if(u!=v)fa[u]=v;
}
std::vector<int> solve(int n){
	vector<int>ans;
	ans.clear();
	int l,r;
	for(int i=0;i<n;i++){
		fa[i]=i;
	}
	for(int i=1;i<=n;i++){
		ans.push_back(0);
	}
	l=getl(0,n-1,0);r=l;
    if(l!=n-1)vnion(l,l+1);
	ans[l]=0;
	int y=query(0,l);
	if(y>1){
		l=getl(0,l,1);
		ans[l]=1;
        if(l!=n-1)vnion(l,l+1);
	}
	else {
		r=getr(l,n-1,1);
		ans[r]=1;
        if(r!=n-1)vnion(r,r+1);
	}
    memset(tag,0,sizeof tag);
    memset(ll, 0,sizeof ll);
	for(int i=2;i<n;i++){
		if(query(l,r)>i){
			tag[i]=1;
			ll[i]=l;
		}
		else if(query(0,r)>i){
			int t=getl(0,r,i);
			l=min(l,t);
			ans[t]=i;
			vnion(t,t+1);
		}
		else {
			int t=getr(l,n-1,i);
			r=max(r,t);
			ans[t]=i;
			if(t!=n-1)vnion(t,t+1);
		}
	}
	for(int i=2;i<=n;i++){
		if(tag[i]){
			int x=findd(ll[i]);
			ans[x]=i;
			vnion(x,x+1);
		}
	}
	return ans;
}
std::vector<int> perm(int n) {
	if(cas!=9&&cas!=10){
		return solve(n);
	}
	vector<int>ans;
	ans.clear();
	memset(pos,0,sizeof pos);
	memset(q,0,sizeof q);
	for(int i=0;i<n;i++)ans.push_back(0);
	for(int i=1;i<n;i++){
		q[i]=query(0,i);
	}
	for(int i=1;i<n;i++){
		if(q[i]!=q[i-1]){
			ans[i]=q[i];
			pos[i]=1;
		}
	}
	int j=1;
	for(int i=1;i<n;i++){
		if(ans[i]!=0)continue;
		while(pos[j])j++;
		ans[i]=j;
	} 
    return ans;
}
