#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+5;
int sum[N<<2];
void init(int c, int t) {
	return;
}
map<pair<int,int>,int>mp;
int ask(int l,int r){
	if(mp.count({l,r}))return mp[{l,r}];
	return mp[{l,r}]=query(l,r);
}
std::vector<int>ans;
int findl(int l,int r,int ql,int qr,int rt){
	if(l>qr||r<ql||!sum[rt])return -1;
	if(l==r)return l;
	int mid=l+r>>1;
	if(ql<=l&&r<=qr){
		int y=findl(l,mid,ql,qr,rt<<1);
		if(y==-1)return findl(mid+1,r,ql,qr,rt<<1|1);
		return y;
	}
	int y=findl(l,mid,ql,qr,rt<<1);
	if(y==-1)return findl(mid+1,r,ql,qr,rt<<1|1);
	return y;
}
int findr(int l,int r,int ql,int qr,int rt){
	if(l>qr||r<ql||!sum[rt])return -1;
	if(l==r)return l;
	int mid=l+r>>1;
	if(ql<=l&&r<=qr){
		int y=findr(mid+1,r,ql,qr,rt<<1|1);
		if(y==-1)return findr(l,mid,ql,qr,rt<<1);
		return y;
	}
	int y=findr(mid+1,r,ql,qr,rt<<1|1);
	if(y==-1)return findr(l,mid,ql,qr,rt<<1);
	return y;
}
void upd(int p,int l,int r,int rt,int v){
	if(l==r){
		ans[l]=v;
		sum[rt]=0;
		return ;
	}
	int mid=l+r>>1;
	if(p<=mid)upd(p,l,mid,rt<<1,v);
	else upd(p,mid+1,r,rt<<1|1,v);
	sum[rt]=sum[rt<<1]+sum[rt<<1|1];
}
void bd(int l,int r,int rt){
	if(l==r){
		sum[rt]=1;
		return ;
	}
	int mid=l+r>>1;
	bd(l,mid,rt<<1);bd(mid+1,r,rt<<1|1);
	sum[rt]=sum[rt<<1]+sum[rt<<1|1];
}
std::vector<int> perm(int n){
	int l=0,r=0,cur=1,ls=0;
	mp.clear();
	mp[{0,n-1}]=n;
	for(int i=n-1;~i;i--){
		if(ask(0,i)==0){
			l=r=i+1;
			if(ask(0,i+1)!=1)ls=1;
			break;
		}
	}
	bd(0,n-1,1);ans.clear();ans.resize(n);
	upd(l,0,n-1,1,0);

	while(l>0||r<n-1){
		if(!ls){
			if(r==n-1){ls=1;continue;}
			int t=ask(l,n-1);
			if(t==cur){ls=1;continue;}
			while(ask(0,r)<t){
				++r;
				int x=min(ask(0,r),t);
				while(cur<x){
					int p=findr(0,n-1,l,r,1);
					// if(cur==1)cout<<r<<' '<<p<<"QWQ\n";
					upd(p,0,n-1,1,cur++);
					// cout<<cur<<'\n';
				}
			}
		}else{
			int t=ask(0,r);
			assert(t!=cur);
			ls=0;
			while(ask(l,n-1)<t){
				--l;
				int x=min(ask(l,n-1),t);
				while(cur<x){
					int p=findl(0,n-1,l,r,1);
					// cout<<p<<'\n';
					upd(p,0,n-1,1,cur++);
				}
			}
		}
	}
	
	assert(cur==n);
	// for(int i=0;i<n;i++)cout<<ans[i]<<' ';
	// cout<<'\n';
	return ans;
}
