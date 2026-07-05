#include<iostream>
#include<cstdio>
#include<algorithm>
#include<vector>
#include "perm.h"
using namespace std;
int sb;
void init(int _sb,int T)
{
	sb=_sb;
	return;
}
int wddd(int l,int r)
{
	return query(l-1,r-1);
}
vector<int>hs(int n)
{
	int m=0;
	vector<int>a(n+1,-1),v(n);
	for(int i=1;i<=n;i++)
	{
		int ck;
		if((ck=wddd(1,i))>m)
		{
			a[i]=m;
			v[m]=1;
			m=ck;
		}
	}
	int kl=n-1;
	for(int i=n;i>=1;i--)
	{
		if(a[i]==-1)
		{
			while(v[kl])
				kl--;
			a[i]=kl--;
		}
	}
	a.erase(a.begin());
	return a;
}
vector<int>sh(int n)
{
	vector<int>a(n+1); 
	int l=1,r=n;
	while(l<=r)
	{
		int mi=(l+r)/2;
		if(wddd(1,mi)==0)
			l=mi+1;
		else
			r=mi-1;
	}
	r=l;
	int f=0;
	for(int i=1;i<n;i++)
	{
		if(f)
		{
			if(r==n||wddd(l,r+1)==i)
			{
				f=0;
				l--;
				a[l]=i;
			}
			else
			{
				r++;
				a[r]=i;
			}
		}
		else
		{
			if(l==1||wddd(l-1,r)==i)
			{
				f=1;
				r++;
				a[r]=i;
			}
			else
			{
				l--;
				a[l]=i;
			}
		}
	}
	a.erase(a.begin());
	return a;
}
vector<int>perm(int n)
{
	if(sb==9||sb==10)
		return hs(n);
	if(sb==11||sb==12)
		return sh(n);
	vector<int>a(n+1),p(n+1),v(n),g;
	int l=0,r=0,m=1;
	for(int i=1;i<=n;i++)
	{
		p[i]=query(0,i-1);	
		if(p[i]&&!l)
			l=r=i,a[i]=0;	
	}
	while(l>1||r<n)
	{
		int w,ck;
		if(p[r]>m)
		{	
			for(w=l-1;w>=1&&(ck=wddd(w,r))==m;w--);
			a[w]=m;
			v[m]=1;
			for(int i=w+1;i<l;i++)
				g.push_back(i);
			l=w;
			m=ck;
		}
		else
		{
			for(w=r+1;w<=n&&(ck=wddd(l,w))==m;w++);
			a[w]=m;
			v[m]=1;
			for(int i=r+1;i<w;i++)
				g.push_back(i);
			r=w;
			m=ck;			
		}
	}
	int kl=n-1;
	for(auto i=g.rbegin();i!=g.rend();i++)
	{
		while(v[kl])
			kl--;
		a[*i]=kl--;	
	}
	a.erase(a.begin());
	return a;
}
