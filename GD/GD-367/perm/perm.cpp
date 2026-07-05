#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int ts;
void init(int c,int t){
	if(c==9||c==10)ts=1;
	if(c==11||c==12)ts=2;
	return;
}
vector<int> perm(int n){
	vector<int>ans(n,-1);
	vector<bool>nd(n,0);
	vector<pair<int,int> >seq(n);
	vector<int>c(n+1);
	map<pair<int,int>,int>mp;
	if(ts==2){
		int i;
		for(i=0;i<n;i++){
			int q=query(i+1,n-1);
			ans[i]=q;
			if(q==0)break;
		}
		for(i=i+1;i<n;i++){
			int q=query(0,i-1);
			ans[i]=q;
		}
		return ans;
	}
	int l=0,r=n-1;
	if(ts==1)r=0;
	while(l<r){
		int mid=(l+r)>>1; 
		int q=0;
		if(mp[{0,mid}])q=mp[{0,mid}]-1;
		else q=query(0,mid),mp[{0,mid}]=q+1;
		if(q==0)l=mid+1;
		else r=mid;
	}
	ans[l]=0;
	int x=l+1;
	for(;x<=n;x+=x&(-x))c[x]++;
	int mn=l,mx=l;
	for(int i=1;i<n;i++){
		int q=0;
		if(mp[{mn,mx}])q=mp[{mn,mx}]-1;
		else q=query(mn,mx),mp[{mn,mx}]=q+1;
		if(q>i){
			nd[i]=1;
			seq[i]={mn,mx};
			continue;
		}
		if(mx==n-1){
			l=0,r=mn-1;
			while(l<r){
				int mid=(l+r+1)>>1;
				int q=0;
				if(mp[{mid,mx}])q=mp[{mid,mx}]-1;
				else q=query(mid,mx),mp[{mid,mx}]=q+1;
				if(q==i)r=mid-1;
				else l=mid;
			}
			mn=l;
			ans[l]=i;
			int x=l+1;
			for(;x<=n;x+=x&(-x))c[x]++;
		}
		else{
			int q=0;
			if(mp[{0,mx}])q=mp[{0,mx}]-1;
			else q=query(0,mx),mp[{0,mx}]=q+1;
			if(q!=i){
				l=0,r=mn-1;
				while(l<r){
					int mid=(l+r+1)>>1;
					int q=0;
					if(mp[{mid,mx}])q=mp[{mid,mx}]-1;
					else q=query(mid,mx),mp[{mid,mx}]=q+1;
					if(q==i)r=mid-1;
					else l=mid;
				}
				mn=l;
				ans[l]=i;
				int x=l+1;
				for(;x<=n;x+=x&(-x))c[x]++;
			}
			else{
				l=mx+1,r=n-1;
				while(l<r){
					int mid=(l+r)>>1;
					int q=0;
					if(mp[{mn,mid}])q=mp[{mn,mid}]-1;
					else q=query(mn,mid),mp[{mn,mid}]=q+1;
					if(q==i)l=mid+1;
					else r=mid;
				}
				mx=l;
				ans[l]=i;
				int x=l+1;
				for(;x<=n;x+=x&(-x))c[x]++;
			}
		}
	}
	for(int i=0;i<n;i++){
		if(nd[i]==0)continue;
		l=seq[i].first,r=seq[i].second;
		while(l<r){
			int mid=(l+r)>>1;
			int res=0;
			int x=mid+1;
			for(;x;x-=x&(-x))res+=c[x];
			x=l;
			for(;x;x-=x&(-x))res-=c[x];
			if(res==mid-l+1)l=mid+1;
			else r=mid;
		}
		ans[l]=i;
		int x=l+1;
		for(;x<=n;x+=x&(-x))c[x]++;
	}
	return ans;
}
