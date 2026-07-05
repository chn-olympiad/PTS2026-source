#include "perm.h"
#include<bits/stdc++.h>
#define ll long long
using namespace std;
int op;
void init(int c, int t){ op=c;return;}
std::vector<int> perm(int n)
{
	vector<int> ans(n,-1);
	int f=1,l,r,x,mid,ls,rr;
	if(op==9||op==10)
	{
		ans[0]=0;
		for(int i=1;i<n;i++)
		{
			x=query(0,i);
			if(x>f)
			{
				for(int j=1,k=f+1;j<i&&k<x;j++)
				{ if(ans[j]==-1) ans[j]=k,k++;}
				ans[i]=f,f=x;
			}
		}
		return ans;
	}
	for(int i=0;i<n;i++)
	{
		x=query(i,i);
		if(x>0){ l=r=i;break;}
	}
	ans[l]=0;
	while(f<n)
	{
		if(op==11||op==12)
		{
			if(l>0)
			{
				x=query(l-1,r);
				if(x>f) ans[--l]=f,f++;
				else ans[++r]=f,f++;
			}
			else ans[++r]=f,f++;
			continue;
		}
		ls=0,rr=l-1;
		while(ls<rr)
		{
			mid=(ls+rr+1)>>1,x=query(mid,r);
			if(x>f) ls=mid;
			else rr=mid-1;
		}
		x=query(ls,r);
		if(x>f)
		{
			for(int j=ls+1,k=f+1;j<=r&&k<x;j++)
			{ if(ans[j]==-1) ans[j]=k,k++;}
			ans[ls]=f,f=x,l=ls;continue ;
		}
		ls=r+1,rr=n-1;
		while(ls<rr)
		{
			mid=(ls+rr)>>1,x=query(l,mid);
			if(x>f) rr=mid;
			else ls=mid+1;
		}
		x=query(l,ls);
		for(int j=l,k=f+1;j<ls&&k<x;j++)
		{ if(ans[j]==-1) ans[j]=k,k++;}
		ans[ls]=f,f=x,r=ls;
	}
    return ans;
}
