#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int k,ans[30005],f[30005],g[30005];
void init(int c, int t) {
	k=c;
    return;
}
vector<int> perm(int n){
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout);
	vector<int>v;
	for(int i=0;i<=n;i++)ans[i]=0,f[i]=i-1,g[i]=i+1;
    if(k>12||k<9){
		int l=0,r=n-1,L,R,mid=(l+r+1)/2;
		while(l<r){
			if(query(0,mid))r=mid;
			else l=mid+1;
			mid=(l+r+1)/2;
		}
		L=R=l,ans[l]=0,g[f[l]]=g[l],f[g[l]]=f[l];
		for(int i=1;i<n;i++){
			if(query(0,R)>i){
				int l=0,r=L-1,s,mid=(l+r+1)/2;
				while(l<r){
					if(query(mid,R)>i)l=mid+1;
					else r=mid;
					mid=(l+r+1)/2;
				}
				l--,L=l,ans[l]=i,s=query(L,R);
				if(s>i){
					for(int j=i+1;j<s;j++)g[f[l]]=g[l],f[g[l]]=f[l],l=g[l],ans[l]=j;
					i=s-1;
				}
			}
			else{
				int l=R+1,r=n-1,s,mid=(l+r+1)/2;
				while(l<r){
					if(query(L,mid)>i)r=mid;
					else l=mid+1;
					mid=(l+r+1)/2;
				}
				R=l,ans[l]=i,s=query(L,R);
				if(s>i){
					for(int j=i+1;j<s;j++)g[f[l]]=g[l],f[g[l]]=f[l],l=f[l],ans[l]=j;
					i=s-1;
				}
			}
		}
	}
	else if(k<11){
		int x,y=1,l;
		for(int i=1;i<n;i++){
			x=query(0,i),l=i;
			for(int j=y;j<x;j++)ans[l]=j,g[f[l]]=g[l],f[g[l]]=f[l],l=f[l];
		}
	}
	else{
		int l=0,r=n-1,L,R,mid=(l+r+1)/2;
		while(l<r){
			if(query(0,mid))r=mid;
			else l=mid+1;
			mid=(l+r+1)/2;
		}
		L=R=l,ans[l]=0;
		for(int i=1;i<n;i++)if(L>0){
			if(query(L-1,R)>i)ans[L-1]=i,L--;
			else ans[R+1]=i,r++;
		}
		else ans[R+1]=i,r++;
	}
	for(int i=0;i<n;i++)v.push_back(ans[i]);
    return v;
}
