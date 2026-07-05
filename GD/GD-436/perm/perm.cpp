#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef long long ll;
const int MAXN=1e5+5;

int query(int l,int r);

void init(int c,int t){
	return ;
}

bool vis[MAXN];
int num[MAXN];

vector<int> perm(int n){
	for(int i=0;i<=n;++i) vis[i]=0,num[i]=n;
	int l=0,r=n-1;
	
	while(r-l>1){
		int mid=l+(r-l>>1);
		if(query(l,mid)) r=mid;
		else l=mid+1;
	}
	if(query(l,l)==0) l=r;
	
	int p0=l;
	num[p0]=0;vis[0]=1;
	int nxt=1,lst=0;
	l=p0,r=p0;
	while(nxt<n){
		if(l<=n-1&&query(l,n-1)>nxt){
			
			int lo=r+1,hi=n-1;
			while(hi-lo>1){
				int mid=lo+(hi-lo>>1);
				if(query(l,mid)>nxt) hi=mid;
				else lo=mid+1;
			}
			if(query(l,lo)==nxt) lo=hi;
			
			r=lo;
			num[r]=nxt;
		}
		else{
			
			int lo=0,hi=l-1;
			while(hi-lo>1){
				int mid=lo+(hi-lo>>1);
				if(query(mid,r)>nxt) lo=mid;
				else hi=mid-1;
			}
			if(query(hi,r)==nxt) hi=lo;
			
			l=hi;
			num[l]=nxt;
		}
		vis[nxt]=1;
		lst=nxt;
		nxt=query(l,r);
//		cout<<lst<<' '<<nxt<<":\n";
//		cout<<l<<' '<<r<<"\n\n";
		for(int i=lst+1,j=l;i<=nxt-1;++i){
			for(;j<=r&&num[j]!=n;++j);
			vis[i]=1,num[j]=i;
		}
		
	}
	for(int i=0,j=0;i<=n;++i){
		if(!vis[i]){
			for(;num[j]!=n&&j<n;++j);
			num[j]=i;
		}
	}
	vector<int> ans(n);
	for(int i=0;i<n;++i) ans[i]=num[i];
	return ans;
}
