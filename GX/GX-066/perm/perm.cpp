#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}
vector<int> perm(int n) {
	int a[30004];
	int b[30004];
	int d[30004];
	vector<int>g;
	memset(a,-1,sizeof(a));
	memset(b,0,sizeof(b));
	g.clear();
	int l=0,r=n-1;
	
	int mid;
	int ans;
	int st;
	while(abs(l-r)>1)
	{
		mid=(l+r)/2;
		ans=query(l,r);
		if(ans==0)
		{
			l=mid+1;
		}
		else
		{
			r=mid;
		}
		
	}
	ans=query(l,l);
	if(ans==1)
	{
		a[l]=0;
		st=l;
		
	}
	else
	{
		a[r]=0;
		st=r;
	}
	l=0,r=n-1;
	for(int i=st;i<=r;i++)
	{
		d[i]=query(l,i);
		if(i!=st)
		{
			if(d[i]!=d[i-1])
			{
				a[i]=d[i-1];
				b[d[i-1]]=1;
			}
		}
	}
	for(int i=st;i>=0;i--)
	{
		d[i]=query(i,r);
		if(i!=st)
		{
			if(d[i]!=d[i+1])
			{
				a[i]=d[i+1];
				b[d[i+1]]=1;
			}
		}
	}
	for(int i=0;i<st;i++)
	{
		if(a[i]==-1)
		{
			ans=a[i-1];
			int flag=1;
			while(ans<n&&flag==1)
			{
				ans+=1;
				if(b[ans]==0)
				{
					b[ans]=1;
					a[i]=ans;
					flag=0;
				}
			}
		}
	}
	for(int i=n-1;i>st;i--)
	{
		if(a[i]==-1)
		{
			ans=a[i+1];
			int flag=1;
			while(ans<n&&flag==1)
			{
				ans+=1;
				if(b[ans]==0)
				{
					b[ans]=1;
					a[i]=ans;
					flag=0;
				}
			}
		}
	}
	for(int i=0;i<n;i++)
	{
		g.push_back(a[i]);
	}
	return g;
}
