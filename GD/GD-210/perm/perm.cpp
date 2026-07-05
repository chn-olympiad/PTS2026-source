#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int c;
void init(int _c,int t){c=_c;return;}
map<pair<int,int>,int>mp;
int ask(int l,int r)
{
	if(mp.count({l,r}))return mp[{l,r}];
	return mp[{l,r}]=query(l,r);
}
vector<int>solve1(int n)
{
	vector<int>ans(n);
	int l=0,r=n-1;
	while(l<r)
	{
		int mid=(l+r)>>1;
		if(ask(0,mid))r=mid;
		else l=mid+1;
	}
	int i=0;
	while(l>0&&r<n-1)
	{
		int k=ask(l,n-1);
		if(k==i+1){ans[--l]=++i;continue;}
		while(i<k-1)ans[++r]=++i;
	}
	while(l>0)ans[--l]=++i;
	while(r<n-1)ans[++r]=++i;
//	cerr<<"ans = ";
//	for(int v:ans)cerr<<v<<" ";
//	cerr<<"\n";
	return ans;
}
const int N=3e4+10;
struct BIT
{
	int c[N],n;
	void add(int i){i++;for(;i<=n;i+=(i&-i))c[i]++;}
	int sum(int i){i++;int s=0;for(;i;i-=(i&-i))s+=c[i];return s;}
	bool que(int l,int r){return sum(r)-sum(l-1)!=r-l+1;}
}T;
void clear(int n)
{
	T.n=n;for(int i=1;i<=n;i++)T.c[i]=0;
	mp.clear();
}
vector<int>perm(int n)
{
	clear(n);
//	if(c==11||c==12)return solve1(n);
	vector<int>ans(n);
	int l=0,r=n-1;
	while(l<r)
	{
		int mid=(l+r)>>1;
		if(ask(0,mid))r=mid;
		else l=mid+1;
	}
	ans[l]=0,T.add(l);
	for(int i=0;i<=l;i++)mp[{0,i-1}]=0,ask(i,n-1);
	for(int i=l+1;i<n;i++)mp[{i,n-1}]=0,ask(0,i-1);
	for(int i=1;i<n;)
	{
//		cerr<<i<<" : ";
		int k;
		if(l==0||ask(l,n-1)>i)
		{
//			cerr<<"#1 ";
			int ll=r+1,rr=n-1;
			while(ll<rr)
			{
				int mid=(ll+rr)>>1;
				if(ask(0,mid)>i)rr=mid;
				else ll=mid+1;
			}
			r=ll,ans[ll]=i,T.add(ll);
			k=min(ask(0,r),ask(l,n-1));
//			cerr<<ll<<" "<<k<<"\n";
		}
		else
		{
//			cerr<<"#2 ";
			int ll=0,rr=l-1,res=0;
			while(ll<=rr)
			{
				int mid=(ll+rr)>>1;
				if(ask(mid,n-1)>i)ll=mid+1,res=mid;
				else rr=mid-1;
			}
			l=res,ans[res]=i,T.add(res);
			k=min(ask(0,r),ask(l,n-1));
//			cerr<<res<<" "<<k<<"\n";
		}
		for(int j=i+1;j<k;j++)
		{
			int ll=l+1,rr=r-1;
			while(ll<rr)
			{
				int mid=(ll+rr)>>1;
				if(T.que(ll,mid))rr=mid;
				else ll=mid+1;
			}
//			cerr<<j<<" : "<<ll<<"\n";
			ans[ll]=j,T.add(ll);
		}
		i=k;
//		cerr<<"l = "<<l<<"  r = "<<r<<"\n";
	}
//	cerr<<"ans = ";
//	for(int v:ans)cerr<<v<<" ";
//	cerr<<"\n";
	return ans;
}
