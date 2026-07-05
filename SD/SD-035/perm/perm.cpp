#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+5;
int C,st[N];
void init(int c, int t){C=c;}
int query(int l,int r);
vector<int>perm(int n){
	vector<int>ans(n);
	for(int i=0;i<n;i++)ans[i]=-1;
	if(C==9||C==10){
		ans[0]=0;
		for(int i=1,now=1,l=1;i<n;i++){
			int x=query(0,i);
			if(x>now){
				ans[i]=now;
				for(int j=now+1;j<x;l++){
					if(ans[l]==-1)ans[l]=j++;
				}
				now=x;
			}
		}
		return ans;
	}
	if(C==11||C==12){
		int l=0,r=n-1,_0;
		while(l<=r){
			int mid=l+r>>1;
			if(query(0,mid))_0=mid,r=mid-1;
			else l=mid+1;
		}
		ans[_0]=0;
		l=r=_0;
		int mex=1;
		while(l>0||r<n-1){
			if(l>0){
				int x=query(l-1,r);
				if(x==mex)ans[++r]=mex++;
				else ans[--l]=mex++;
			}
			else ans[++r]=mex++;
		}
		return ans;
	}
	else{
		int l=0,r=n-1,_0;
		while(l<=r){
			int mid=l+r>>1;
			if(query(0,mid))_0=mid,r=mid-1;
			else l=mid+1;
		}
		ans[_0]=0;
		l=r=_0;
		int mex=1,L,R,rs,tmp;
		int tp=0;
		while(mex<n){
			if(query(l,n-1)>mex){
				L=r+1,R=n-1;
				while(L<=R){
					int mid=L+R>>1;
					int x=query(l,mid);
					if(x>mex)rs=mid,R=mid-1,tmp=x;
					else L=mid+1;
				}
				for(int i=r+1;i<=rs;i++)st[++tp]=i;
				r=rs;
			}
			else{
				L=0,R=l-1;
				while(L<=R){
					int mid=L+R>>1;
					int x=query(mid,r);
					if(x>mex)rs=mid,L=mid+1,tmp=x;
					else R=mid-1;
				}
				for(int i=l-1;i>=rs;i--)st[++tp]=i;
				l=rs;
			}
			for(int i=mex;i<tmp;i++)ans[st[tp--]]=i;
			mex=tmp;
		}
		return ans;
	}
}

