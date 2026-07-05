#include <bits/stdc++.h>
#include "perm.h"
int C,T,L,R;
std::vector<int> v;

void init(int c,int t) {C=c;T=t;}
int lf(int l,int r,int R,int x)
{
	int mid;
	while (l<r)
	{
		mid=(l+r+1)>>1;
		if (query(mid,R)>x) l=mid;
		else r=mid-1;
	}
	return l;
}
int rt(int L,int l,int r,int x)
{
	int mid;
	while (l<r)
	{
		mid=(l+r)>>1;
		if (query(L,mid)>x) r=mid;
		else l=mid+1;
	}
	return l;
}
std::vector<int> perm(int n)
{
	v.clear();
	for (int i=0;i<n;i++) v.push_back(-1);
	L=R=rt(0,0,n-1,0);v[L]=0;
	int lx=0,x;
	while (L>0||R<n-1)
	{
		x=query(L,R);
		if (query(0,R)>x)
		{
			v[L=lf(0,L-1,R,x)]=x;
			for (int i=R,j=x-1;j>lx;--i) v[i]=((~v[i])?v[i]:j--);
		}
		else
		{
			v[R=rt(L,R+1,n-1,x)]=x;
			for (int i=L,j=lx+1;j<x;++i) v[i]=((~v[i])?v[i]:j++);
		}
		lx=x;
	}
	for (int i=0,j=lx+1;j<n;i++) v[i]=((~v[i])?v[i]:j++);
	
//	for (int i=0;i<n;i++) printf("%d ",v[i]);
//	printf("\n");
	return v;
}

