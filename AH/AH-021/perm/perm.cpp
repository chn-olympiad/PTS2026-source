#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
map<int,map<int,int>> mp;
int C;
void init(int c,int t)
{
	C=c;
}
int qry(int l,int r)
{
	if(mp[l][r])return mp[l][r];
	return mp[l][r]=query(l,r);
}
vector<int> perm(int n)
{
	mp.clear();
	mp[0][n-1]=n;
	vector<int> a(n,-1);
	int l=0,r=n-1;
	if(C==12||C==13)
	{
		for(int i=n-1;i>0;i--)
		{
			if(qry(l,r-1)==i)a[r--]=i;
			else a[l++]=i;
		}
		a[l]=0;
		return a;
	}
	if(C==9||C==10)
	{
		l=r=0;
		a[0]=0;
	}
	else
	{
		while(l<r)
		{
			int mid=(l+r)>>1;
			if(qry(l,mid))r=mid;
			else l=mid+1;
		}
		a[l]=0;
	}
	int i;
	for(i=1;l>0&&r<n-1;)
	{
		if(qry(1,r)>i)
		{
			int l1=1,r1=l-1;
			while(l1<r1)
			{
				int mid=(l1+r1+1)>>1;
				if(qry(mid,r)>i)l1=mid;
				else r1=mid-1;
			}
			for(int j=i,p=l1;j<qry(l1,r);j++)
			{
				while(a[p]!=-1)p++;
				a[p]=j;
			}
			l=l1;
			i=qry(l1,r);
		}
		else
		{
			int l1=r+1,r1=n-1;
			while(l1<r1)
			{
				int mid=(l1+r1)>>1;
				if(qry(l,mid)>i)r1=mid;
				else l1=mid+1;
			}
			for(int j=i,p=l1;j<qry(l,l1);j++)
			{
				while(a[p]!=-1)p--;
				a[p]=j;
			}
			r=l1;
			i=qry(l,l1);
		}
	}
	while(l>0)
	{
		int l1=l-1;
		while(qry(l1,r)==i)l1--;
		for(int j=i,p=l1;j<qry(l1,r);j++)
		{
			while(a[p]!=-1)p++;
			a[p]=j;
		}
		l=l1;
		i=qry(l1,r);
	}
	while(r<n-1)
	{
		int l1=r+1;
		while(qry(l,l1)==i)l1++;
		for(int j=i,p=l1;j<qry(l,l1);j++)
		{
			while(a[p]!=-1)p--;
			a[p]=j;
		}
		r=l1;
		i=qry(l,l1);
	}
	return a;
}
