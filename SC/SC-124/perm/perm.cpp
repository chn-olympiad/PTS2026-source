#include "perm.h"
#include<bits/stdc++.h>
#define fir first 
#define sec second 
#define pii pair<int,int>
#define fep(i,s,e) for(int i=s;i<e;i++) 
#define pef(i,s,e) for(int i=s;i>e;i--) 
#define rep(i,s,e) for(int i=s;i<=e;i++) 
#define per(i,s,e) for(int i=s;i>=e;i--) 
using namespace std;
const int N=3e4+5;
int c,t,n,l,r,a[N],tot[N],bel[N];
pii alr[N];
vector<int>ans,b;
void init(int c,int t){
	return;
}
void pre(){
	b.clear();
	ans.clear();
	rep(i,1,n){
		a[i]=n;
		tot[i]=0;
		bel[i]=n;
	}
	l=r=0;
}
int find(int mex){
	int res; 
	if(query(0,r)>mex){//在左边 
		res=0;
		int L=0,R=l-1;
		while(L<=R){
			int mid=(L+R)/2;
			if(query(mid,r)<=mex){
				R=mid-1;
			}
			else{
				L=mid+1;
				res=mid;
			}
		}
	}
	else{//在右边 
		res=n-1;
		int L=r+1,R=n-1;
		while(L<=R){
			int mid=(L+R)/2;
			if(query(l,mid)<=mex){
				L=mid+1;
			}
			else{
				R=mid-1;
				res=mid;
			}
		}
	}
	return res;
}
vector<int>perm(int nn){
	n=nn;
	pre();
	fep(i,0,n){
		int val=query(i,i);
		if(val==1){
			a[0]=i;
			l=r=i;
			break;
		}
	}
	int mex=1,val;
	while(mex<n){
		int pl=find(mex);
		int nxt=mex;
		if(pl<l){
			nxt=query(pl,r);
			fep(i,mex+1,nxt){
				alr[i]={pl+1,r-1};
			}
			l=pl;
		}
		else{
			nxt=query(l,pl);
			fep(i,mex+1,nxt){
				alr[i]={l+1,pl-1};
			}
			r=pl;
		}
		a[mex]=pl;
		mex=nxt;
	}
	fep(i,0,n){
		ans.emplace_back(n);
	}
	fep(i,0,n){
		if(a[i]==n)continue;
		ans[a[i]]=i;
	}
	fep(i,0,n){
		if(a[i]!=n)continue;
		int L=alr[i].fir;
		int R=alr[i].sec;
		rep(j,L,R){
			if(ans[j]==n){
				ans[j]=i;
				break;
			}
		}
	}
	return ans;
}