#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c,int t)
{
	return;
}
vector<int> perm(int n)
{
	vector<int> b(n);
	for(int i=0;i<n;++i)
	{
		b[i]=-1;
	}
	int l=0,r=n-1,x;
	while(l<r)
	{
		int mid=(l+r)>>1;
		x=query(l,mid);
		if(x)
		{
			r=mid;
		}
		else
		{
			l=mid+1;
		}
	}
	b[r]=0;
	int ll=l,rr=r,js=0;
	for(int i=1;rr-ll+1<n&&i<n;++i)
	{
		if(ll)
		{
			x=query(0,rr);
			if(x>i)
			{
				x=query(ll,rr);
				if(x>i)
				{
					int j=x-i;
					i=i+j-1;
					for(int k=ll+1;k<rr&&j;++k)
					{
						if(!(~b[k]))
						{
							b[k]=++js;
							--j;
						}
					}
					continue;
				}
				l=0;
				r=ll-1;
				while(l<r)
				{
					int mid=(l+r+1)>>1;
					x=query(mid,rr);
					if(x>i)
					{
						l=mid;
					}
					else
					{
						r=mid-1;
					}
				}
				ll=min(l,ll);
				rr=max(l,rr);
				b[l]=++js;
			}
			else
			{
				l=rr+1;
				r=n-1;
				while(l<r)
				{
					int mid=(l+r)>>1;
					x=query(ll,mid);
					if(x>i)
					{
						r=mid;
					}
					else
					{
						l=mid+1;
					}
				}
				ll=min(r,ll);
				rr=max(r,rr);
				b[r]=++js;
			}
		}
		else
		{
			x=query(ll,rr);
			if(x>i)
			{
				int j=x-i;
				i=i+j-1;
				for(int k=ll+1;k<rr&&j;++k)
				{
					if(!(~b[k]))
					{
						b[k]=++js;
						--j;
					}
				}
				continue;
			}
			l=rr+1;
			r=n-1;
			while(l<r)
			{
				int mid=(l+r)>>1;
				x=query(ll,mid);
				if(x>i)
				{
					r=mid;
				}
				else
				{
					l=mid+1;
				}
			}
			ll=min(r,ll);
			rr=max(r,rr);
			b[r]=++js;
		}
	}
	for(int i=0;i<n;++i)
	{
		if(!(~b[i]))
		{
			b[i]=++js;
		}
	}
	return b;
}