#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=5e4+10,inf=1e9;
void init(int c,int t){
	return;
}
#define lc(p) (p<<1)
#define rc(p) (p<<1|1)
#define PII pair<int,int>
#define fi first
#define se second
struct node{int l,r,mn,id;}tr[N<<2];
void pushup(int p)
{
	if(tr[lc(p)].mn<=tr[rc(p)].mn)
	{
		tr[p].mn=tr[lc(p)].mn;
		tr[p].id=tr[lc(p)].id;
	}
	else
	{
		tr[p].mn=tr[rc(p)].mn;
		tr[p].id=tr[rc(p)].id;
	}
}
void bt(int p,int l,int r)
{
	tr[p]={l,r,inf,0};
	if(l==r){tr[p].mn=0;tr[p].id=l;return;}
	int mid=(l+r)>>1;
	bt(lc(p),l,mid);bt(rc(p),mid+1,r);
	pushup(p);
}
void change(int p,int x,int k)
{
	if(tr[p].l>x||tr[p].r<x)return;
	if(tr[p].l==tr[p].r)
	{
		tr[p].mn=k;
		return;
	}
	change(lc(p),x,k);change(rc(p),x,k);
	pushup(p);
}
PII get(int p,int l,int r)
{
	if(tr[p].l>r||tr[p].r<l)return {inf,0};
	if(l<=tr[p].l&&r>=tr[p].r)return {tr[p].mn,tr[p].id};
	PII n1=get(lc(p),l,r),n2=get(rc(p),l,r);
	if(n1.fi<=n2.fi)return n1;
	else return n2;
}
map<PII,int>mp;
int qry(int l,int r)
{
	if(!mp[{l,r}])mp[{l,r}]=query(l,r);
	return mp[{l,r}];
}
vector<int>perm(int n)
{
	bt(1,1,n);mp.clear();
	vector<int>ve;ve.resize(n);
	int L=1,R=n,anss=n; 
	while(L<=R)
	{
		int mid=(L+R)>>1;
		if(qry(L-1,mid-1)!=0)R=mid-1,anss=mid;
		else L=mid+1;
	}
	ve[anss-1]=0;change(1,anss,1);
	L=anss,R=anss;
	for(int i=1;i<n;i++)
	{
		if( qry(L-1,R-1) > i)
		{
			int res=get(1,L,R).se;
			change(1,res,1);
			ve[res-1]=i;
		}
		else if(L!=1&&qry(1-1,R-1)>i)
		{
			int l=1,r=L-1,ans=1;
			while(l<=r)
			{
				int mid=(l+r)>>1;
				if(qry(mid-1,R-1)>i)
					l=mid+1,ans=mid;
				else r=mid-1;
			}
			change(1,ans,1);
			L=ans;
			ve[ans-1]=i;
		}
		else if(R!=n)
		{
			int l=R+1,r=n,ans=n;
			while(l<=r)
			{
				int mid=(l+r)>>1;
				if(qry(L-1,mid-1)>i)
					r=mid-1,ans=mid;
				else l=mid+1;
			}
			change(1,ans,1);
			R=ans;
			ve[ans-1]=i;
		}
	}
	return ve;
}
