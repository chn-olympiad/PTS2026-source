#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
int c,t,fa[30005];
int find(int x)
{
	if (x==fa[x])
	{
		return x;
	}
	return fa[x]=find(fa[x]);
}
void init(int c, int t)
{
	::c=c;
	::t=t;
}
std::vector<int> perm(int n)
{
	map<int,map<int,int> >f;
	std::vector<int>a(n),L(n),R(n);
	for (int i=0;i<=n+1;i++)
	{
		fa[i]=i; 
	}
	int ans,ll,rr;
	int l=0,r=n-1;
	for (int i=0;i<n;i++)
	{
		a[i]=-1;
	}
	while (l<=r)
	{
		int mid=(l+r)/2;
		if (((f.count(0)&&f[0].count(mid))?f[0][mid]:f[0][mid]=query(0,mid))>=1)
		{
			ans=mid;
			r=mid-1;
		}
		else
		{
			l=mid+1; 
		}
	}
	
	a[ans]=0;
	ll=ans,rr=ans;
	L[0]=R[0]=ans;
	fa[ans]=ans+1;
	for (int i=1;i<n;i++)
	{
		int x=((f.count(ll)&&f[ll].count(rr))?f[ll][rr]:f[ll][rr]=query(ll,rr));
		
		int y=((f.count(0)&&f[0].count(rr))?f[0][rr]:f[0][rr]=query(0,rr));
		if (x>=i+1)
		{
			int j=ll+1;
			a[find(j)]=i;
			fa[find(ll+1)]=find(ll+1)+1;
		}
		else if (y>=i+1)
		{
			l=0,r=ll-1;
			while (l<=r)
			{
				int mid=(l+r)/2;
				if (((f.count(mid)&&f[mid].count(rr))?f[mid][rr]:f[mid][rr]=query(mid,rr))>=i+1)
				{
					ans=mid;
					l=mid+1;
				}
				else
				{
					r=mid-1; 
				}
			}
			a[ans]=i;
			ll=ans;
			fa[ans]=find(ans+1);
		}
		else
		{
			
			l=rr+1,r=n-1;
			while (l<=r)
			{
				int mid=(l+r)/2;
				if (((f.count(ll)&&f[ll].count(mid))?f[ll][mid]:f[ll][mid]=query(ll,mid))>=i+1)
				{
					ans=mid;
					r=mid-1;
				}
				else
				{
					l=mid+1;
				}
			}
			a[ans]=i;
			rr=ans;
			fa[ans]=find(ans+1);
		}
	}
	return a;
}
