#include "perm.h"

#include <bits/stdc++.h>
using namespace std;

#define rep(i,l,r) for(int i=(l);i<=(r);i++)
#define req(i,l,r) for(int i=(l);i< (r);i++)
#define per(i,r,l) for(int i=(r);i>=(l);i--)

void init(int c,int t){
	
}
vector<int> perm(int n){
	vector<int>ans(n,-1);
	vector<bool>vis(n+1,0);
	int l=0,r=n-1,mex=n,q,p,mi;
	p=-1;
	mi=-1;
	while(mex){
		r--;
		if(l>r){p=l,ans[0]=0,vis[0]=1;break;}
		q=query(l,r);
		if(q<mex){
			mex=q;
			ans[r+1]=q;
			vis[q]=1;
		}
		if(q==0){p=r+1;break;}
	}
	mex=n;
	r=n-1;
	while(mex){
		l++;
		if(l>p)break;
		q=query(l,r);
		if(q<mex){
			mex=q;
			ans[l-1]=q;
			vis[q]=1;
		}
		if(q==0)break;
	}
	int num=0;
	rep(i,0,p){
		if(ans[i]==-1){
			while(vis[num])num++;
			ans[i]=num,vis[num]=1;
		}else num=ans[i];
	}
	per(i,n-1,p){
		if(ans[i]==-1){
			while(vis[num])num++;
			ans[i]=num,vis[num]=1;
		}else num=ans[i];
	}
	return ans;
}
