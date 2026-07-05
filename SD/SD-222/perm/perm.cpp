#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int tp,p1,p2,a[30004],bu[100005];
void init(int c,int t)
{
	if(c<9||c>12)tp=0;
	if(c==9||c==10)tp=1;
	if(c==11||c==12)tp=2;
}
int bsz(int n)
{
	int l=0,r=n-1,mid,ans=n;
	while(l<=r)
	{
		mid=l+r>>1;
		if(query(l,mid)){ans=mid;r=mid-1;}
		else l=mid+1;
	}
	return ans;
}
void solve0(int n,int p)
{
	p1=1;p2=a[p]=0;int l=p,r=p;
	for(int i=1;i<n;)
	{
		if(query(0,r)==i)
		{
			int w=i,tmp=r;
			for(;;)
			{
				if(r!=tmp)bu[++p2]=r;
				r++;w=query(l,r);
				if(w!=i)break;
			}
			a[r]=i;
			for(int j=i+1;j<w;j++)a[bu[p1++]]=j;
			i=w;
		}
		else
		{
			int w=i,tmp=l;
			for(;;)
			{
				if(l!=tmp)bu[++p2]=l;
				l--;w=query(l,r);
				if(w!=i)break;
			}
			a[l]=i;
			for(int j=i+1;j<w;j++)a[bu[p1++]]=j;
			i=w;
		}
	}
}
void solve1(int n)
{
	p1=1;p2=a[0]=0;int r=0;
	for(int i=1;i<n;)
	{
		int w=i,tmp=r;
		for(;;)
		{
			if(r!=tmp)bu[++p2]=r;
			r++;w=query(0,r);
			if(w!=i)break;
		}
		a[r]=i;
		for(int j=i+1;j<w;j++)a[bu[p1++]]=j;
		i=w;
	}
}
void solve2(int n,int p)
{
	a[p]=0;int l=p,r=p;
	for(int i=1;i<n;i++)
	{
		if(query(0,r)==i)a[++r]=i;
		else a[--l]=i;
	}
}
vector<int> perm(int n)
{
	if(tp!=1)
	{
		int pos=bsz(n);
		if(tp)solve2(n,pos);
		else solve0(n,pos);
	}
	else solve1(n);
	vector<int>ans;ans.clear();
	for(int i=0;i<n;i++)ans.push_back(a[i]);
	return ans;
}
