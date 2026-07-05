#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
#define pb push_back
#define N 31000
int p[N],vis[N],w,ll[N],rr[N];
vector<int> k,ans;
void init(int c,int t){
	return ;
}
int qq(int l,int r){
	if(l==0&&r==w-1){
		return w;
	}
	if(l==0){
		if(rr[r]!=-1){
			return rr[r];
		}
		return (rr[r]=query(l,r));
	}
	else{
		if(ll[l]!=-1){
			return ll[l];
		}
		return (ll[l]=query(l,r));
	}
}
vector<int> perm(int n){
	for(int i=0;i<=n;i++){
		ll[i]=rr[i]=-1;
		p[i]=vis[i]=0;
	}
	k.clear();
	w=n;
	int l=0,r=n-1;
	while(r>=0&&qq(l,r)!=0){
		r--;
	}
	r++;
	l=r;
	for(int i=1;i<=n-1;i++){
		int x=i;
		if(qq(l,n-1)!=x&&qq(0,r)!=x){
			p[k.back()]=x;
			vis[k.back()]=1;
			k.pop_back();
			continue;
		}
		if(qq(l,n-1)==x){
			while(1){
				if(qq(l,n-1)!=x){
					p[l]=x;
					vis[l]=1;
					break;
				}
				if(!vis[l]){
					k.pb(l);
					vis[l]=1;
				}
				l--;
			}
		}
		else{
			while(1){
				if(qq(0,r)!=x){
					p[r]=x;
					vis[r]=1;
					break;
				}
				if(!vis[r]){
					k.pb(r);
					vis[r]=1;
				}
				r++;
			}
		}
	}
	ans.clear();
	for(int i=0;i<=n-1;i++){
		ans.pb(p[i]);
	}
	return ans;
}