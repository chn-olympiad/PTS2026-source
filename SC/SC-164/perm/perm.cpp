#include<bits/stdc++.h>
#include "perm.h"
#define ll long long
#define Pii pair<int,int>
#define fi first
#define se second

using namespace std;
const int N=3e4+10;

int fl,p[N];
vector<Pii> vt;
vector<int> ans;
bitset<N> vis;

void init(int c,int t)
{
	if(c==9||c==10) fl=1;
	if(c==11||c==12) fl=2;
}

void dfs(int l,int r,int x,int n)
{
	if(l==0&&r==n-1) return;
	if(l&&query(0,r)>x)
	{
		int L=0,R=l-1,mi,res=0;
		while(L<=R)
		{
			mi=(L+R)>>1;
			if(query(mi,r)>x) L=mi+1,res=mi;
			else R=mi-1;
		}
		p[res]=x; vis[x]=1; vt.push_back({res+1,l-1});
		dfs(res,r,query(res,r),n);
	}
	else
	{
		int L=r+1,R=n-1,mi,res=n-1;
		while(L<=R)
		{
			mi=(L+R)>>1;
			if(query(l,mi)>x) R=mi-1,res=mi;
			else L=mi+1;
		}
		p[res]=x; vis[x]=1; vt.push_back({r+1,res-1});
		dfs(l,res,query(l,res),n);
	}
}

void solve(int n)
{
	p[0]=0; vis[0]=1;
	int la=1,lax=1;
	for(int i=1;i<n;++i)
	{
		int nw=query(0,i);
		if(nw>la)
		{
			p[i]=la; vis[la]=1; la=nw;
			vt.push_back({lax,i-1}); lax=i+1;
		}
	}
}

void dfs2(int l,int r,int x,int n)
{
	if(l==r) {p[l]=0; return;}
	if(query(l+1,r)==x-1) p[l]=x-1,dfs2(l+1,r,x-1,n);
	else p[r]=x-1,dfs2(l,r-1,x-1,n);
}

vector<int> perm(int n)
{
	vt.clear(); ans.clear(); vis.reset();
	for(int i=0;i<n;++i) p[i]=1e9;
	if(fl==1) solve(n);
	else if(fl==2) dfs2(0,n-1,n,n);
	else
	{
		int L=0,R=n-1,mi,res=0;
		while(L<=R)
		{
			mi=(L+R)>>1;
			if(query(0,mi)>0) R=mi-1,res=mi;
			else L=mi+1;
		}
		vis[0]=1; p[res]=0;
		dfs(res,res,1,n);
	}
	int nw=0;
	for(auto a:vt)
	{
//		cout<<a.fi<<" "<<a.se<<"\n";
		for(int i=a.fi;i<=a.se;++i)
		{
			while(vis[nw]) ++nw;
			p[i]=nw; ++nw;
		}
	}
	for(int i=0;i<n;++i) ans.push_back(p[i]);
//	for(auto a:ans) cerr<<a<<" "; cout<<"\n";
	return ans;
}