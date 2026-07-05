#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c,int t){

}
int get0(int l,int r){
	if(l==r) return l;
	int mid=(l+r)>>1;
	if(query(l,mid)) return get0(l,mid);
	else return get0(mid+1,r);
}
pair<int,int> getl(int s,int t,int l,int r,int mex){
	int ans=-1,ans2=-1;
	while(s<=t){
		int mid=(s+t)>>1;
		int tmp=query(mid,r);
		if(tmp>mex){
			s=mid+1;
			ans=mid;
			ans2=tmp;
		}
		else t=mid-1;
	}
	return make_pair(ans,ans2);
}
pair<int,int> getr(int s,int t,int l,int r,int mex){
	int ans=-1,ans2=-1;
	while(s<=t){
		int mid=(s+t)>>1;
		int tmp=query(l,mid);
		if(tmp>mex){
			t=mid-1;
			ans=mid;
			ans2=tmp;
		}
		else s=mid+1;
	}
	return make_pair(ans,ans2);
}
vector<int> perm(int n){
	//63_63_6_3_6_6_6_3_6- 63_63_6_3_6_6_6_3_6-
	//6_6_3_3_6_3_6 3_.5__3_2_16 6633 2_2__3__2_1_6- 3_3_3_6_3_3_2_#1_ 2_6_7_2_3.2_ 26_7_6-  
	vector<int> p(n,-1);
	vector<bool> vis(n);
	int l=get0(0,n-1);  
	int r=l,mex=1;
	p[l]=0;vis[0]=1;
	while(l>0||r<n-1){
		bool failed=0;
		if(l!=0){
			pair<int,int> res=getl(0,l-1,l,r,mex);
			if(res.first!=-1){
				p[res.first]=mex;
				vis[mex]=1;
				for(int i=mex+1,j=res.first+1;i<res.second&&j<l;i++,j++) p[j]=i,vis[i]=1;
				mex=res.second;
				l=res.first;
			}
			else failed=1;
		}
		if(r!=n-1&&(l==0||failed)){
			pair<int,int> res=getr(r+1,n-1,l,r,mex);  
			if(res.first!=-1){
				p[res.first]=mex;
				vis[mex]=1;
				for(int i=mex+1,j=res.first-1;i<res.second&&j>r;i++,j--) p[j]=i,vis[i]=1;
				mex=res.second;
				r=res.first;
			}
		}
	}
	int j=0;
	for(int i=0;i<n;i++) 
		if(p[i]==-1){
			while(j<n&&vis[j]) ++j;
			p[i]=j;
			vis[j]=1;
		}
	return p;
}

