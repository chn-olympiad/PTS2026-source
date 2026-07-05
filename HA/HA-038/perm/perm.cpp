#include<bits/stdc++.h>
#include"perm.h"
using namespace std;

void init(int c,int t)
{
	return;
}

std::vector<int>perm(int n)
{
	vector<int>a(n),vis(n+100);
	for(int i=0;i<n;i++)
		vis[i]=0;
	int l=0,r=n-1,d=-1;
	while(l<=r)
	{
		int mid=l+r>>1;
		int ls=query(l,mid);
		if(ls>=1)
			d=mid,r=mid-1;
		else
			l=mid+1;
	}
	a[d]=0;
	l=d,r=d;
	vis[0]=1;
	int maxx=1,sj=0;
	int ls=0;
	for(int i=1;i<n;i++)
	{
		int lastl=l,lastr=r;
		if(query(0,r)>maxx)
		{
			int L=0,R=l-1,xb=-1;
			while(L<=R)
			{
				int mid=L+R>>1;
				if(query(mid,r)>maxx)
					xb=mid,L=mid+1;
				else
					R=mid-1;
			}
			while(vis[maxx]!=0)
				maxx++;
			a[xb]=maxx;
			vis[maxx]=1;
			sj=max(sj,maxx);
			l=xb;		
		}
		else
		{
			int L=r+1,R=n-1,xb=-1;
			while(L<=R)
			{
				int mid=L+R>>1;
				if(query(l,mid)>maxx)
					xb=mid,R=mid-1;
				else
					L=mid+1;
			}
			while(vis[maxx]!=0)
				maxx++;
			a[xb]=maxx;
			vis[maxx]=1;
			sj=max(sj,maxx);
			r=xb;
		}
		maxx=query(l,r);
		if(maxx>sj+1)
		{
			for(int p=l;p<=r&&ls<maxx;p++)
			{
				if(a[p]==0&&p!=d)
				{
					while(vis[ls]!=0)
						ls++;
					if(ls>=maxx)
						break;
					vis[ls]=1;
					a[p]=ls;
				}
			}
		}
		if(maxx==n)
			break;
	}
	for(int i=0;i<n;i++)
	{
		if(i!=d&&a[i]==0)
		{
			while(vis[ls]!=0)
				ls++;
			vis[ls]=1;
			a[i]=ls;
		}
	}
	return a;
}

